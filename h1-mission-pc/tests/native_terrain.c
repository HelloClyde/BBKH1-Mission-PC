#include "platform/terrain.h"
#include "platform/runtime.h"
#include <SDL.h>
#include <direct.h>
#include <io.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(value)                                                                               \
    do {                                                                                           \
        if (!(value)) {                                                                            \
            fprintf(stderr, "FAIL terrain line%d: %s\n", __LINE__, #value);                        \
            return 1;                                                                              \
        }                                                                                          \
    } while (0)

/** 写入两种明显不同的草色，覆盖非整数采样和相邻地图格的颜色跳变。 */
static int write_atlas(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f)
        return 0;
    uint32_t header[8] = {0, 1, 64, 32, 96, 48, 2, 1};
    memcpy(header, "H1TX", 4);
    fwrite(header, 4, 8, f);
    for (int frame = 0; frame < 2; ++frame)
        for (int y = 0; y < 48; ++y)
            for (int x = 0; x < 96; ++x) {
                float u = (x + .5f) / 96 + (y + .5f) / 48 - .5f,
                      v = -(x + .5f) / 96 + (y + .5f) / 48 + .5f;
                uint32_t p = frame ? 0xff96af78u : 0xff507841u;
                if (u < -.02f || u > 1.02f || v < -.02f || v > 1.02f)
                    p = 0;
                fwrite(&p, 4, 1, f);
            }
    fclose(f);
    return 1;
}

/** 直接验收真实公开入口：连续边缘、镜头稳定、地图修改失效、内存边界及旧包回退。 */
int main(void)
{
    CHECK(SDL_Init(SDL_INIT_TIMER) == 0);
    char root[160], textures[180], materials[180], atlas[200], material[200];
    snprintf(root, sizeof(root), "terrain-probe-%lu", GetCurrentProcessId());
    CHECK(!_mkdir(root));
    snprintf(textures, sizeof(textures), "%s/textures", root);
    CHECK(!_mkdir(textures));
    snprintf(materials, sizeof(materials), "%s/terrain", root);
    CHECK(!_mkdir(materials));
    snprintf(atlas, sizeof(atlas), "%s/00741.h1tx", textures);
    CHECK(write_atlas(atlas));
    snprintf(material, sizeof(material), "%s/grass-detail.h1td", materials);
    FILE *f = fopen(material, "wb");
    CHECK(f);
    uint32_t header[7] = {0, 1, 8, 8, 360, 192, 256};
    memcpy(header, "H1TD", 4);
    fwrite(header, 4, 7, f);
    int16_t zeros[64];
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x)
            zeros[y * 8 + x] = ((x ^ y) & 1) ? 512 : -512;
    fwrite(zeros, 2, 64, f);
    fclose(f);
    SdlGameRuntime *r = &g_sdl_runtime;
    r->display.render_width = 960;
    r->display.render_height = 544;
    strcpy(r->display.texture_directory, textures);
    uint32_t *allocation = calloc(960 * 544 + 2, 4);
    CHECK(allocation);
    allocation[0] = 0x12345678;
    allocation[960 * 544 + 1] = 0xabcdef12;
    r->canvas_pixels[0] = allocation + 1;
    uint32_t cells[40 * 128];
    for (int y = 0; y < 128; ++y)
        for (int x = 0; x < 40; ++x)
            cells[y * 40 + x] = (uint32_t)((x + (y / 2)) & 1);
    CHECK(sdl_terrain_draw(r, 741, 128, 64, 40, 128, cells, 0));
    CHECK(allocation[0] == 0x12345678 && allocation[960 * 544 + 1] == 0xabcdef12);
    unsigned black = 0;
    for (int i = 0; i < 960 * 544; ++i)
        black += r->canvas_pixels[0][i] == 0;
    CHECK(black == 0);
    uint32_t a = r->canvas_pixels[0][112 * 960 + 95], b = r->canvas_pixels[0][112 * 960 + 97];
    CHECK(abs((int)(a >> 8 & 255) - (int)(b >> 8 & 255)) < 14);
    uint32_t stable = r->canvas_pixels[0][302 * 960 + 202];
    CHECK(sdl_terrain_draw(r, 741, 129, 65, 40, 128, cells, 0));
    CHECK(r->canvas_pixels[0][300 * 960 + 200] == stable);
    CHECK(sdl_terrain_draw(r, 741, 640, 64, 40, 128, cells, 0));
    CHECK(sdl_terrain_draw(r, 741, 128, 320, 40, 128, cells, 0));
    CHECK(sdl_terrain_draw(r, 741, 128, 64, 40, 128, cells, 0));
    CHECK(r->canvas_pixels[0][302 * 960 + 202] == stable);
    for (unsigned i = 0; i < 40 * 128; ++i)
        cells[i] = 1;
    CHECK(sdl_terrain_draw(r, 741, 128, 64, 40, 128, cells, 0));
    CHECK((r->canvas_pixels[0][112 * 960 + 96] >> 8 & 255) > 165);
    CHECK(sdl_terrain_draw(r, 741, -32, -16, 40, 128, cells, 0));
    CHECK(r->canvas_pixels[0][0] == 0);
    free(allocation);
    r->display.render_width = 1920;
    r->display.render_height = 1080;
    allocation = calloc(1920 * 1080 + 2, 4);
    CHECK(allocation);
    allocation[0] = 0x12345678;
    allocation[1920 * 1080 + 1] = 0xabcdef12;
    r->canvas_pixels[0] = allocation + 1;
    CHECK(sdl_terrain_draw(r, 741, 128, 64, 40, 128, cells, 0));
    CHECK(allocation[0] == 0x12345678 && allocation[1920 * 1080 + 1] == 0xabcdef12);
    CHECK((r->canvas_pixels[0][300 * 1920 + 300] >> 8 & 255) > 165);
    black = 0;
    for (int i = 0; i < 1920 * 1080; ++i)
        black += r->canvas_pixels[0][i] == 0;
    CHECK(black == 0);
    char other[200];
    snprintf(other, sizeof(other), "%s/00742.h1tx", textures);
    f = fopen(other, "wb");
    CHECK(f);
    uint32_t wrong_header[8] = {0, 1, 64, 32, 96, 48, 1, 1};
    memcpy(wrong_header, "H1TX", 4);
    fwrite(wrong_header, 4, 8, f);
    for (int i = 0; i < 96 * 48; ++i) {
        uint32_t pixel = 0xff709060;
        fwrite(&pixel, 4, 1, f);
    }
    fclose(f);
    uint32_t retained = r->canvas_pixels[0][0];
    CHECK(!sdl_terrain_draw(r, 742, 128, 64, 40, 128, cells, 0));
    CHECK(r->canvas_pixels[0][0] == retained);
    _unlink(other);
    sdl_terrain_shutdown(r);
    /* A matching optional world surface must actually replace the procedural
     * RGB. A real tile edit must invalidate it and restore the original path. */
    char world_path[220];snprintf(world_path,sizeof(world_path),"%s/world-00741.h1wg",materials);
    uint32_t hash=2166136261u;
    for(unsigned i=0;i<40*128;++i)hash=(hash^(cells[i]&0x7fff))*16777619u;
    uint32_t world_header[11]={0,1,741,hash,40,128,1,1312,1056,1,0};memcpy(world_header,"H1WG",4);
    f=fopen(world_path,"wb");CHECK(f);CHECK(fwrite(world_header,4,11,f)==11);
    for(int i=0;i<1312*1056;++i){uint32_t p=0xff234567u;CHECK(fwrite(&p,4,1,f)==1);}
    fclose(f);
    uint32_t original_pixel=r->canvas_pixels[0][300*1920+300];
    CHECK(sdl_terrain_draw(r,741,128,64,40,128,cells,0));
    uint32_t ground_rgb=0;CHECK(sdl_terrain_color_at(r,140,70,&ground_rgb));
    CHECK(ground_rgb==0x96af78 || ground_rgb==0x507841);
    CHECK(!sdl_terrain_color_at(r,-1,70,&ground_rgb));
    CHECK(r->canvas_pixels[0][300*1920+300]==0x234567);
    cells[0]=0;
    CHECK(sdl_terrain_draw(r,741,128,64,40,128,cells,0));
    CHECK(r->canvas_pixels[0][300*1920+300]==original_pixel);
    CHECK(!_unlink(world_path));sdl_terrain_shutdown(r);
    free(allocation);
    CHECK(!_unlink(material));
    allocation = calloc(1920 * 1080, 4);
    CHECK(allocation);
    r->canvas_pixels[0] = allocation;
    r->canvas_pixels[0][0] = 0x998877;
    CHECK(!sdl_terrain_draw(r, 741, 128, 64, 40, 128, cells, 0));
    CHECK(r->canvas_pixels[0][0] == 0x998877);
    sdl_terrain_shutdown(r);
    /* Accepted atlas mode needs no grass material and must preserve exact colors on
     * both sides of every diamond, including noninteger output scales and cache edges. */
    char selector[220];snprintf(selector,sizeof(selector),"%s/atlas-ground.h1at",materials);
    f=fopen(selector,"wb");CHECK(f);
    uint32_t selected[4]={0,1,1,741};memcpy(selected,"H1AT",4);
    CHECK(fwrite(selected,4,4,f)==4);fclose(f);
    for(int y=0;y<128;++y)for(int x=0;x<40;++x)cells[y*40+x]=(x+y/2)&1;
    CHECK(sdl_terrain_draw(r,741,128,64,40,128,cells,0));
    for(int i=0;i<1920*1080;++i)
        CHECK(allocation[i]==0x96af78 || allocation[i]==0x507841);
    stable=allocation[302*1920+202];
    CHECK(sdl_terrain_draw(r,741,129,65,40,128,cells,0));
    CHECK(allocation[300*1920+200]==stable);
    CHECK(sdl_terrain_draw(r,741,-32,-16,40,128,cells,0));CHECK(allocation[0]==0);
    sdl_terrain_shutdown(r);CHECK(!_unlink(selector));
    free(allocation);
    r->canvas_pixels[0] = NULL;
    _unlink(atlas);
    _rmdir(textures);
    _rmdir(materials);
    _rmdir(root);
    SDL_Quit();
    puts("Terrain seams/cache/map edits/negative cameras/fallback passed");
    return 0;
}
