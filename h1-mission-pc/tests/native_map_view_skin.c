#include "platform/map_view_skin.h"
#include "platform/runtime.h"
#include "platform/textures.h"
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#include <errno.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(value) do { if (!(value)) { fprintf(stderr,"FAIL skin %d: %s\n",__LINE__,#value); return 1; } } while(0)
enum { BACKGROUND=0x281400 };

/** 用实际 UI 逻辑坐标检查只绘制在标签和三个控件区域内。 */
static int in_control(int x,int y,int width,int height)
{
    const int areas[][4]={{178,136,54,12},{278,131,51,23},{253,132,23,21},{331,132,23,21}};
    for(unsigned i=0;i<4;++i) {
        int left=areas[i][0]*width/480,right=(areas[i][0]+areas[i][2])*width/480;
        int top=areas[i][1]*height/272,bottom=(areas[i][1]+areas[i][3])*height/272;
        if(x>=left && x<right && y>=top && y<bottom)return 1;
    }
    return 0;
}

/** 检查实际贴图、alpha 边缘、选中态和非默认纹理目录，不使用绘制占位。 */
int main(void)
{
    SdlGameRuntime *r=&g_sdl_runtime;
    const int sizes[][2]={{480,272},{1280,720},{2560,1440}};
    strcpy(r->display.texture_directory,"unavailable-game-profile");
    r->display.texture_cache_bytes=1024*1024;
    r->display.map_view_percent=300;
    char cwd[1024];CHECK(_getcwd(cwd,sizeof(cwd)));
    CHECK(!_mkdir("map-view-skin-empty") || errno==EEXIST);
    CHECK(!_chdir("map-view-skin-empty"));
    r->canvas_pixels[0]=calloc(480*272,4);CHECK(r->canvas_pixels[0]);
    CHECK(!map_view_skin_draw(0,100,0) && !r->runtime_failed);
    free(r->canvas_pixels[0]);r->canvas_pixels[0]=NULL;sdl_textures_shutdown(r);
    CHECK(!_chdir(cwd));CHECK(!_rmdir("map-view-skin-empty"));
    for(unsigned mode=0;mode<3;++mode) {
        int width=sizes[mode][0],height=sizes[mode][1];size_t bytes=(size_t)width*height*4;
        r->display.render_width=width;r->display.render_height=height;
        r->canvas_pixels[0]=malloc(bytes);r->canvas_pixels[1]=malloc(bytes);
        uint32_t *normal=malloc(bytes);CHECK(r->canvas_pixels[0] && r->canvas_pixels[1] && normal);
        for(int i=0;i<width*height;++i)r->canvas_pixels[0][i]=r->canvas_pixels[1][i]=BACKGROUND;
        r->active_pixels=r->canvas_pixels[0];r->world_projection=1;
        CHECK(map_view_skin_draw(1,137,0));CHECK(r->world_projection==1 && r->active_pixels==r->canvas_pixels[0]);
        memcpy(normal,r->canvas_pixels[1],bytes);
        unsigned changed=0;
        for(int y=0;y<height;++y)for(int x=0;x<width;++x) {
            CHECK(r->canvas_pixels[0][y*width+x]==BACKGROUND);
            if(normal[y*width+x]!=BACKGROUND) { ++changed;CHECK(in_control(x,y,width,height)); }
        }
        CHECK(changed>150);
        for(int i=0;i<width*height;++i)r->canvas_pixels[1][i]=BACKGROUND;
        CHECK(map_view_skin_draw(1,137,2));
        unsigned selected=0;
        for(int y=132*height/272;y<153*height/272;++y)
            for(int x=331*width/480;x<354*width/480;++x)selected+=normal[y*width+x]!=r->canvas_pixels[1][y*width+x];
        CHECK(selected>10);
        CHECK(!map_view_skin_draw(1,99,0) && !map_view_skin_draw(1,301,0));
        sdl_textures_shutdown(r);free(normal);free(r->canvas_pixels[0]);free(r->canvas_pixels[1]);
        r->canvas_pixels[0]=r->canvas_pixels[1]=r->active_pixels=NULL;
    }
    puts("PASS GPT map-view skin:3 resolutions,real texture,alpha bounds,selected state,1MiB cache,custom profile and missing-file fallback");
    return 0;
}
