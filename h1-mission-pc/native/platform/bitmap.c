#include "platform/bitmap.h"
#include "platform/runtime.h"
#include "platform/textures.h"
#include "platform/gpu_scene.h"
#include <stdlib.h>

/** 从原图数据中读取一个像素并统一为 ARGB，24 位颜色使用不透明 alpha。 */
static uint32_t bitmap_color(SdlGameRuntime *runtime, uint32_t address, unsigned depth)
{
    if (depth == 32)
        return native_read_u32(runtime, address);
    if (depth == 24)
        return 0xff000000u | native_read_u8(runtime, address) |
               (uint32_t)native_read_u8(runtime, address + 1) << 8 |
               (uint32_t)native_read_u8(runtime, address + 2) << 16;
    uint32_t color = native_read_u16(runtime, address);
    return 0xff000000u | ((color & 0xf800) << 8) | ((color & 0x7e0) << 5) | ((color & 31) << 3);
}

/** 解码一个原始图格；图格尾部保护像素按原渲染规则截断。 */
static uint32_t *bitmap_decode_tile(SdlGameRuntime *runtime, uint32_t address, uint32_t count,
                                    unsigned depth, unsigned flags)
{
    uint32_t *pixels = malloc((size_t)count * 4);
    if (!pixels) {
        runtime_fail(runtime, 0, "bitmap tile allocation");
        return NULL;
    }
    uint32_t written = 0;
    while (written < count) {
        unsigned run = flags & 2 ? native_read_u16(runtime, address)
                                 : 0x8000u | (count > 0x7fff ? 0x7fff : count);
        if (flags & 2)
            address += 2;
        unsigned length = run & 0x7fff;
        if (!length) {
            free(pixels);
            runtime_fail(runtime, 0, "invalid bitmap RLE");
            return NULL;
        }
        if (length > count - written)
            length = count - written;
        for (unsigned index = 0; index < length; ++index) {
            pixels[written++] = bitmap_color(runtime, address, depth);
            if (run & 0x8000)
                address += depth / 8;
        }
        if (!(run & 0x8000))
            address += depth / 8;
    }
    return pixels;
}

/** 用有效 alpha 合成真彩色像素，结果不经过 RGB565 量化。 */
static uint32_t bitmap_blend(uint32_t foreground, uint32_t background, unsigned alpha)
{
    uint32_t output = 0;
    for (unsigned shift = 0; shift < 24; shift += 8)
        output |=
            (((foreground >> shift & 255) * alpha + (background >> shift & 255) * (255 - alpha)) /
             255)
            << shift;
    return output;
}

/** 选怪和实际绘制读取同一图格；透明留白不属于目标，边缘容许一个原逻辑像素。 */
int sdl_bitmap_frame_hit(SdlGameRuntime *runtime,uint32_t image_address,unsigned frame,
                          int logical_width,int logical_height,int x,int y)
{
    if(!image_address || logical_width<=0 || logical_height<=0)return -1;
    int tw=native_read_u16(runtime,image_address),th=native_read_u16(runtime,image_address+2);
    unsigned depth=native_read_u8(runtime,image_address+4),flags=native_read_u8(runtime,image_address+5);
    if(tw!=logical_width || th!=logical_height || tw>4096 || th>4096 ||
       (depth!=16 && depth!=24 && depth!=32))return -1;
    int sw=flags&4?native_read_u16(runtime,image_address+8):tw;
    int sh=flags&4?native_read_u16(runtime,image_address+10):th;
    if(sw<=0 || sh<=0 || sw%tw || sh%th || frame>=(unsigned)(sw/tw)*(sh/th))return -1;
    if(x<0 || y<0 || x>=tw || y>=th)return 0;
    const TextureTile *tile=sdl_texture_tile(runtime,image_address,frame,tw,th);
    uint32_t *decoded=NULL;const uint32_t *pixels;int width=tw,height=th;
    if(tile){pixels=tile->pixels;width=tile->width;height=tile->height;}
    else {
        uint32_t address=flags&4?image_address+native_read_u32(runtime,image_address+12+frame*4):image_address+12;
        decoded=bitmap_decode_tile(runtime,address,(uint32_t)tw*th,depth,flags);pixels=decoded;
    }
    if(!pixels)return -1;
    int hit=0;
    for(int oy=-1;oy<=1 && !hit;++oy)for(int ox=-1;ox<=1;++ox) {
        int lx=x+ox,ly=y+oy;if(lx<0 || ly<0 || lx>=tw || ly>=th)continue;
        int px=(int)(((int64_t)lx*2+1)*width/(2*tw));
        int py=(int)(((int64_t)ly*2+1)*height/(2*th));
        uint32_t color=pixels[(size_t)py*width+px];
        if((color>>24)>=32 && (tile || (color&0xffffff)!=0xff00ff)){hit=1;break;}
    }
    free(decoded);return hit;
}

/** 限定到裁剪区域内的实际像素中心，避免非整数缩放读到相邻图格的分隔线。 */
static void bitmap_sample_bounds(int logical_first, int logical_last, int logical_size,
                                 int texture_size, int *first_sample, int *last_sample)
{
    int first = (int)((2LL * logical_first * texture_size + logical_size - 1) /
                      (2LL * logical_size));
    int past_last = (int)((2LL * logical_last * texture_size + logical_size - 1) /
                          (2LL * logical_size));
    if (first >= past_last) {
        /* 缩小素材的极窄区域可能没有像素中心，使用区域中点最邻近的像素。 */
        first = (int)(((int64_t)logical_first + logical_last) * texture_size /
                      (2LL * logical_size));
        if (first >= texture_size)
            first = texture_size - 1;
        past_last = first + 1;
    }
    *first_sample = first;
    *last_sample = past_last - 1;
}

/** 在单调采样列中查找边界，不逐像素扫描大片全透明留白。 */
static int bitmap_sample_lower_bound(const int *samples, int count, int source_column)
{
    int first = 0, last = count;
    while (first < last) {
        int middle = first + (last - first) / 2;
        if (samples[middle] < source_column) first = middle + 1;
        else last = middle;
    }
    return first;
}

/** 对一格采样；复用横坐标，并仅在透明绘制时跳过已证明 alpha 全零的区间。 */
static void bitmap_raster_tile(SdlGameRuntime *runtime, const uint32_t *pixels, int texture_width,
                               int texture_height, int tile_x, int tile_y, int tile_width,
                               int tile_height, int x, int y, int width, int height, int source_x,
                               int source_y, int transparent, int color_key,
                               unsigned opacity_percent, const TextureAlphaRow *alpha_rows)
{
    int left = source_x > tile_x ? source_x : tile_x;
    int top = source_y > tile_y ? source_y : tile_y;
    int right = source_x + width < tile_x + tile_width ? source_x + width : tile_x + tile_width;
    int bottom =
        source_y + height < tile_y + tile_height ? source_y + height : tile_y + tile_height;
    if (left >= right || top >= bottom)
        return;
    int first_sample_x, last_sample_x, first_sample_y, last_sample_y;
    bitmap_sample_bounds(left - tile_x, right - tile_x, tile_width, texture_width,
                         &first_sample_x, &last_sample_x);
    bitmap_sample_bounds(top - tile_y, bottom - tile_y, tile_height, texture_height,
                         &first_sample_y, &last_sample_y);
    int first_x = display_x(runtime, x + left - source_x);
    int first_y = display_y(runtime, y + top - source_y);
    int last_x = display_x(runtime, x + right - source_x);
    int last_y = display_y(runtime, y + bottom - source_y);
    int stride = display_width(runtime), rows = display_height(runtime);
    if (first_x < 0)
        first_x = 0;
    if (first_y < 0)
        first_y = 0;
    if (last_x > stride)
        last_x = stride;
    if (last_y > rows)
        last_y = rows;
    if (first_x >= last_x || first_y >= last_y || !opacity_percent) return;
    double step_x = (double)display_logical_width(runtime) * texture_width / ((double)stride * tile_width);
    double step_y = (double)display_logical_height(runtime) * texture_height / ((double)rows * tile_height);
    double origin_x = (double)(source_x + display_left(runtime) - x - tile_x) * texture_width / tile_width;
    double origin_y = (double)(source_y + display_top(runtime) - y - tile_y) * texture_height / tile_height;
    int sample_count = last_x - first_x;
    int sample_columns[sample_count]; /* At most 16,384 entries; bounded by display configuration. */
    for (int column = 0; column < sample_count; ++column) {
        int sample = (int)(origin_x + (first_x + column + 0.5) * step_x);
        if (sample < first_sample_x) sample = first_sample_x;
        if (sample > last_sample_x) sample = last_sample_x;
        sample_columns[column] = sample;
    }
    for (int output_y = first_y; output_y < last_y; ++output_y) {
        int sample_y = (int)(origin_y + (output_y + 0.5) * step_y);
        if (sample_y < first_sample_y)
            sample_y = first_sample_y;
        if (sample_y > last_sample_y)
            sample_y = last_sample_y;
        int first_column = 0, past_last_column = sample_count;
        if (transparent && alpha_rows) {
            TextureAlphaRow bounds = alpha_rows[sample_y];
            if (bounds.first == bounds.past_last) continue;
            first_column = bitmap_sample_lower_bound(sample_columns, sample_count, bounds.first);
            past_last_column = bitmap_sample_lower_bound(sample_columns, sample_count, bounds.past_last);
        }
        const uint32_t *source_row = pixels + (size_t)sample_y * texture_width;
        uint32_t *target_row = runtime->active_pixels + (size_t)output_y * stride + first_x;
        for (int column = first_column; column < past_last_column; ++column) {
            uint32_t color = source_row[sample_columns[column]];
            if (transparent && color_key && (color & 0xffffff) == 0xff00ff)
                continue;
            unsigned alpha = (transparent ? color >> 24 : 255) * opacity_percent / 100;
            uint32_t *target = &target_row[column];
            if (alpha == 255)
                *target = (color & 0xffffff) | (runtime->gpu_overlay ? 0xff000000u : 0);
            else if (alpha) {
                unsigned output_alpha = alpha + ((*target >> 24) * (255 - alpha) + 127) / 255;
                *target = bitmap_blend(color, *target, alpha) |
                          (runtime->gpu_overlay ? output_alpha << 24 : 0);
            }
        }
    }
}

/** GPU缓存命中时保持相同裁剪/锚点映射，跳过CPU图格加载。 */
static int bitmap_gpu_tile(SdlGameRuntime *runtime, int x, int y, int width, int height,
    int source_x, int source_y, int column, int row, int tile_width, int tile_height,
    unsigned resource, unsigned frame, int replacement, const uint32_t *pixels,
    int actual_width, int actual_height, int transparent, unsigned opacity)
{
    int left = source_x > column * tile_width ? source_x : column * tile_width;
    int top = source_y > row * tile_height ? source_y : row * tile_height;
    int right = source_x + width < (column + 1) * tile_width ? source_x + width : (column + 1) * tile_width;
    int bottom = source_y + height < (row + 1) * tile_height ? source_y + height : (row + 1) * tile_height;
    SDL_Rect source = {(left-column*tile_width)*actual_width/tile_width,
        (top-row*tile_height)*actual_height/tile_height,
        (right-left)*actual_width/tile_width,(bottom-top)*actual_height/tile_height};
    int dx=display_x(runtime,x+left-source_x),dy=display_y(runtime,y+top-source_y);
    SDL_FRect destination={(float)dx,(float)dy,
        (float)(display_x(runtime,x+right-source_x)-dx),
        (float)(display_y(runtime,y+bottom-source_y)-dy)};
    return sdl_gpu_scene_image(runtime,2,resource,frame,!replacement,pixels,actual_width,actual_height,
        !replacement,&source,&destination,transparent,opacity);
}

/** 按图格遍历源区域，在原坐标不变的情况下绘制任意实际尺寸纹理。 */
void sdl_draw_bitmap(SdlGameRuntime *runtime, int x, int y, int width, int height, int source_x,
                     int source_y, uint32_t image_address, int transparent,
                     unsigned opacity_percent)
{
    int tile_width = native_read_u16(runtime, image_address);
    int tile_height = native_read_u16(runtime, image_address + 2);
    unsigned depth = native_read_u8(runtime, image_address + 4);
    unsigned flags = native_read_u8(runtime, image_address + 5);
    int sheet_width = flags & 4 ? native_read_u16(runtime, image_address + 8) : tile_width;
    int sheet_height = flags & 4 ? native_read_u16(runtime, image_address + 10) : tile_height;
    if (runtime->trace_log && width > 0 && height > 0 && (source_x >= sheet_width || source_y >= sheet_height ||
                              source_x + width <= 0 || source_y + height <= 0))
        fprintf(runtime->trace_log,
                "BITMAP_OUTSIDE resource=%u source=%d,%d size=%dx%d sheet=%dx%d at=%d,%d\n",
                sdl_texture_resource_id(runtime, image_address), source_x, source_y,
                width, height, sheet_width, sheet_height, x, y);
    if (tile_width <= 0 || tile_height <= 0 || tile_width > 4096 || tile_height > 4096 ||
        sheet_width <= 0 || sheet_height <= 0 || sheet_width % tile_width ||
        sheet_height % tile_height || (depth != 16 && depth != 24 && depth != 32) || width <= 0 ||
        height <= 0)
        return;
    if (opacity_percent > 100)
        opacity_percent = 100;
    int start_x = source_x > 0 ? source_x / tile_width : 0;
    int start_y = source_y > 0 ? source_y / tile_height : 0;
    int columns = sheet_width / tile_width, rows = sheet_height / tile_height;
    for (int row = start_y; row < rows && row * tile_height < source_y + height; ++row) {
        for (int column = start_x; column < columns && column * tile_width < source_x + width;
             ++column) {
            unsigned tile_index = row * columns + column;
            if (runtime->gpu_building && runtime->world_projection) {
                TextureFrameInfo info;
                int hd=sdl_texture_frame_info(runtime,image_address,tile_index,tile_width,tile_height,&info);
                if (!hd) info=(TextureFrameInfo){sdl_texture_resource_id(runtime,image_address),tile_index,tile_width,tile_height};
                if (bitmap_gpu_tile(runtime,x,y,width,height,source_x,source_y,column,row,tile_width,tile_height,
                    info.resource_id,info.tile_index,hd,NULL,info.width,info.height,transparent,opacity_percent)) continue;
            }
            TextureTile upload_view;
            const TextureTile *replacement;
            if (runtime->gpu_building && runtime->world_projection)
                replacement=sdl_texture_gpu_tile(runtime,image_address,tile_index,tile_width,tile_height,&upload_view) ? &upload_view : NULL;
            else replacement=sdl_texture_tile(runtime,image_address,tile_index,tile_width,tile_height);
            uint32_t *decoded = NULL;
            const uint32_t *pixels;
            int actual_width = tile_width, actual_height = tile_height;
            if (replacement) {
                pixels = replacement->pixels;
                actual_width = replacement->width;
                actual_height = replacement->height;
            } else {
                uint32_t address = image_address + 12;
                if (flags & 4)
                    address = image_address + native_read_u32(runtime, address + tile_index * 4);
                decoded =
                    bitmap_decode_tile(runtime, address, tile_width * tile_height, depth, flags);
                pixels = decoded;
            }
            if (runtime->gpu_building && runtime->world_projection) {
                bitmap_gpu_tile(runtime,x,y,width,height,source_x,source_y,column,row,tile_width,tile_height,
                    sdl_texture_resource_id(runtime,image_address),replacement ? replacement->tile_index : tile_index,
                    replacement != NULL,pixels,actual_width,actual_height,transparent,opacity_percent);
                free(decoded);
                continue;
            }
            uint64_t profile_start = sdl_profile_clock(runtime);
            bitmap_raster_tile(runtime, pixels, actual_width, actual_height, column * tile_width,
                               row * tile_height, tile_width, tile_height, x, y, width, height,
                               source_x, source_y, transparent, replacement == NULL,
                               opacity_percent, replacement ? replacement->alpha_rows : NULL);
            sdl_profile_section(runtime, PROFILE_BITMAP, profile_start);
            free(decoded);
        }
    }
}
