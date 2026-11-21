#include "platform/runtime.h"
#include "platform/bitmap.h"
#include "platform/textures.h"
#include <direct.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(test) do { if (!(test)) { fprintf(stderr,"FAIL crop line %d: %s\n",__LINE__,#test); return 0; } } while (0)
enum { GUARD_COLOR=0xffffffffu, BUTTON_COLOR=0xff28b864u, CANVAS_COLOR=0x102030u };

/** 生成带白色相邻格的图集，绿按钮由原逻辑区域内的像素中心定义。 */
static int write_guard_atlas(int logical_width,int logical_height,int physical_width,
                            int physical_height,int source_x,int source_y,int width,int height)
{
    FILE *file=fopen("bitmap-crop-probe/00080.h1tx","wb");
    CHECK(file);
    uint32_t header[]={1,logical_width,logical_height,physical_width,physical_height,1,1};
    fwrite("H1TX",1,4,file);fwrite(header,4,7,file);
    for (int y=0;y<physical_height;++y) {
        for (int x=0;x<physical_width;++x) {
            double logical_x=(x+0.5)*logical_width/physical_width;
            double logical_y=(y+0.5)*logical_height/physical_height;
            uint32_t color=(logical_x>=source_x && logical_x<source_x+width &&
                logical_y>=source_y && logical_y<source_y+height)?BUTTON_COLOR:GUARD_COLOR;
            fwrite(&color,4,1,file);
        }
    }
    fclose(file);return 1;
}

/** 从不同屏幕相位及屏幕外位置绘制同一按钮，裁剪边缘不得读入白色邻格。 */
static int check_crop_positions(int logical_width,int logical_height,int source_x,int source_y,
                                int width,int height,int use_hd)
{
    SdlGameRuntime *runtime=&g_sdl_runtime;
    unsigned count=(unsigned)(logical_width*logical_height);
    uint8_t *original=calloc(1,14+count*4);
    CHECK(original);
    original[0]=logical_width;original[1]=logical_width>>8;
    original[2]=logical_height;original[3]=logical_height>>8;
    original[4]=32;original[5]=2;
    uint16_t run=0x8000u|count;memcpy(original+12,&run,2);
    for (unsigned index=0;index<count;++index) {
        int x=index%logical_width,y=index/logical_width;
        uint32_t color=(x>=source_x && x<source_x+width && y>=source_y && y<source_y+height)?BUTTON_COLOR:GUARD_COLOR;
        memcpy(original+14+index*4,&color,4);
    }
    if (use_hd) {
        sdl_texture_source_register(80,(uint32_t)(uintptr_t)original);
        sdl_texture_bind_decoded(runtime,(uint32_t)(uintptr_t)original,(uint32_t)(uintptr_t)original);
    }
    const int resolutions[][2]={{480,272},{960,544},{1280,720},{2560,1440}};
    const int positions[][2]={{-1,-1},{0,0},{1,1},{2,2},{3,3},{7,19},{39,64},{184,128},{397,217},{478,271}};
    for (unsigned resolution=0;resolution<4;++resolution) {
        runtime->display.render_width=resolutions[resolution][0];runtime->display.render_height=resolutions[resolution][1];
        int stride=display_width(runtime),rows=display_height(runtime);
        runtime->active_pixels=runtime->canvas_pixels[0]=malloc(display_canvas_bytes(runtime));
        CHECK(runtime->active_pixels);
        for (unsigned position=0;position<10;++position) {
            int x=positions[position][0],y=positions[position][1];
            for (int pixel=0;pixel<stride*rows;++pixel)runtime->active_pixels[pixel]=CANVAS_COLOR;
            sdl_draw_bitmap(runtime,x,y,width,height,source_x,source_y,(uint32_t)(uintptr_t)original,1,100);
            int left=display_x(runtime,x),top=display_y(runtime,y);
            int right=display_x(runtime,x+width),bottom=display_y(runtime,y+height);
            if(left<0)left=0;if(top<0)top=0;if(right>stride)right=stride;if(bottom>rows)bottom=rows;
            for(int row=top;row<bottom;++row)for(int column=left;column<right;++column) {
                uint32_t actual=runtime->active_pixels[row*stride+column];
                if(actual!=(BUTTON_COLOR&0xffffff)) {
                    fprintf(stderr,"guard bleed: HD=%d canvas=%dx%d position=%d,%d pixel=%d,%d actual=%06x\n",
                        use_hd,stride,rows,x,y,column,row,actual);free(original);return 0;
                }
            }
            if(left>0 && top<bottom)CHECK(runtime->active_pixels[top*stride+left-1]==CANVAS_COLOR);
            if(right<stride && top<bottom)CHECK(runtime->active_pixels[top*stride+right]==CANVAS_COLOR);
        }
        free(runtime->active_pixels);runtime->active_pixels=runtime->canvas_pixels[0]=NULL;
    }
    sdl_textures_shutdown(runtime);free(original);return 1;
}

/** 覆盖真实菜单的非整数图集密度、缩小图集及原图回退，保持同一裁剪契约。 */
int main(void)
{
    _mkdir("bitmap-crop-probe");
    snprintf(g_sdl_runtime.display.texture_directory,sizeof(g_sdl_runtime.display.texture_directory),"bitmap-crop-probe");
    g_sdl_runtime.display.texture_cache_bytes=16*1024*1024;
    if(!write_guard_atlas(9,7,13,11,3,2,3,3) || !check_crop_positions(9,7,3,2,3,3,1))return 1;
    if(!write_guard_atlas(111,175,592,926,0,88,111,43) || !check_crop_positions(111,175,0,88,111,43,1))return 1;
    if(!write_guard_atlas(9,7,4,3,2,2,3,3) || !check_crop_positions(9,7,2,2,3,3,1))return 1;
    if(!check_crop_positions(9,7,3,2,3,3,0))return 1;
    remove("bitmap-crop-probe/00080.h1tx");_rmdir("bitmap-crop-probe");
    puts("PASS source crop isolation across4 resolutions,10 screen phases,HD/low-res/original and clipping");return 0;
}
