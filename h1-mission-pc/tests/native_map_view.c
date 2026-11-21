#include "platform/map_view.h"
#include "platform/bitmap.h"
#include "game/ui/map_view_control.h"
#include "game/resources/images.h"
#include "compat/data_layout.h"
#include "platform/api_tables.h"
#include <SDL.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
/** 本探针提供已解码真实位图；意外读取资源不能用占位数据掩盖。 */
uint32_t resource_load(uint32_t resource_id, int *byte_count_out) { abort(); }
#define CHECK(value) do { if (!(value)) { fprintf(stderr,"FAIL view %d: %s\n",__LINE__,#value); return 1; } } while (0)

/** 配置默认值、范围、原子保存及其他字段保留。 */
static int check_configuration(void)
{
    SdlGameRuntime *r = &g_sdl_runtime;
    const char *path = "map-view-probe.ini";
    FILE *file = fopen(path,"wb"); CHECK(file);
    fputs("# keep this comment\n[display]\nwindow_width=1234\n[assets]\ncache_mb=7\n",file); fclose(file);
    CHECK(display_settings_load(&r->display,path,1)); CHECK(r->display.map_view_percent==100);
    strcpy(r->display_config_path,path);
    CHECK(map_view_save(r,300)); CHECK(display_settings_load(&r->display,path,1));
    CHECK(r->display.map_view_percent==300 && r->display.window_width==1234 && r->display.texture_cache_bytes==7*1024*1024);
    CHECK(map_view_save(r,175)); CHECK(display_settings_load(&r->display,path,1)); CHECK(r->display.map_view_percent==175);
    CHECK(!map_view_save(r,99) && !map_view_save(r,301));
    strcpy(r->display_config_path,"missing-view-directory/probe.ini");
    CHECK(!map_view_save(r,200)); CHECK(r->display.map_view_percent==175);
    file=fopen(path,"wb"); CHECK(file); fputs("[gameplay]\nmap_view_percent=301\n",file); fclose(file);
    CHECK(!display_settings_load(&r->display,path,1));
    file=fopen(path,"wb"); CHECK(file); fputs("[gameplay]\nmap_view_percent=99\n",file); fclose(file);
    CHECK(!display_settings_load(&r->display,path,1)); remove(path);
    return 0;
}

/** 实际位图绘制应呈现原视野外对象，完整画布复制不得留下旧边缘。 */
static int check_projection(void)
{
    SdlGameRuntime *r = &g_sdl_runtime;
    const int resolutions[][2]={{480,272},{960,544},{1280,720},{2560,1440}};
    const int percents[]={100,125,175,200,300};
    uint8_t image[12+30*30*4]={30,0,30,0,32,0,0,0,30,0,30,0};
    uint32_t green=0xff00ff00u;
    for(int i=0;i<900;++i)memcpy(image+12+i*4,&green,4);
    for(unsigned resolution=0;resolution<4;++resolution) {
        r->display.render_width=resolutions[resolution][0];r->display.render_height=resolutions[resolution][1];
        r->canvas_pixels[0]=calloc(1,display_canvas_bytes(r));r->canvas_pixels[1]=malloc(display_canvas_bytes(r));
        CHECK(r->canvas_pixels[0] && r->canvas_pixels[1]);r->active_pixels=r->canvas_pixels[0];
        for(unsigned i=0;i<5;++i) {
            r->display.map_view_percent=percents[i];r->world_projection=1;
            CHECK(display_x(r,map_view_left(r))==0 && display_y(r,map_view_top(r))==0);
            CHECK(display_x(r,map_view_right(r))==display_width(r));
            CHECK(display_y(r,map_view_bottom(r))==display_height(r));
            CHECK(display_x(r,240)==display_width(r)/2 && display_y(r,136)==display_height(r)/2);
            CHECK(map_view_input_x(r,240)==240 && map_view_input_y(r,136)==136);
            for(int x=0;x<480;x+=17) {
                int world=map_view_input_x(r,x), physical=display_x(r,world);
                CHECK(abs(physical-x*display_width(r)/480)<=display_width(r)/480+1);
            }
            memset(r->active_pixels,0,display_canvas_bytes(r));
            sdl_draw_bitmap(r,700,136,30,30,0,0,(uint32_t)(uintptr_t)image,0,100);
            unsigned count=0;for(int p=0;p<display_width(r)*display_height(r);++p) count+=r->active_pixels[p]==0x00ff00;
            CHECK((percents[i]==300 && count>0) || (percents[i]<200 && !count) || percents[i]==200);
            /* Also traverse the actual game resource wrapper, whose old screen
             * cull used to hide all NPC sprites beyond the original viewport. */
            memset(r->active_pixels,0,display_canvas_bytes(r));
            (&g_image_is_decoded)[80]=1;
            *(uint32_t *)(&g_decoded_images+80*12)=(uint32_t)(uintptr_t)image;
            image_draw(80,700,136,30,30,0,0,0,0);
            unsigned wrapped=0;for(int p=0;p<display_width(r)*display_height(r);++p)wrapped+=r->canvas_pixels[0][p]==0x00ff00;
            CHECK(wrapped==count);
            const int edge_positions[][2]={{700,136},{-300,136},{240,400},{240,-150}};
            for(unsigned edge=0;edge<4;++edge) {
                int x=edge_positions[edge][0],y=edge_positions[edge][1];
                memset(r->canvas_pixels[0],0,display_canvas_bytes(r));
                sdl_draw_bitmap(r,x,y,30,30,0,0,(uint32_t)(uintptr_t)image,0,100);
                uint32_t *reference=malloc(display_canvas_bytes(r));CHECK(reference);
                memcpy(reference,r->canvas_pixels[0],display_canvas_bytes(r));
                memset(r->canvas_pixels[0],0,display_canvas_bytes(r));
                image_draw(80,x,y,30,30,0,0,0,0);
                CHECK(!memcmp(reference,r->canvas_pixels[0],display_canvas_bytes(r)));
                memset(r->canvas_pixels[0],0,display_canvas_bytes(r));
                image_draw_blended(80,x,y,30,30,0,0,0,0,100);
                CHECK(!memcmp(reference,r->canvas_pixels[0],display_canvas_bytes(r)));
                memset(r->canvas_pixels[0],0,display_canvas_bytes(r));
                image_frame_draw(80,30,30,0,x,y,0,0);
                CHECK(!memcmp(reference,r->canvas_pixels[0],display_canvas_bytes(r)));
                memset(r->canvas_pixels[0],0,display_canvas_bytes(r));
                image_frame_draw_blended(80,30,30,0,x,y,0,0,100);
                CHECK(!memcmp(reference,r->canvas_pixels[0],display_canvas_bytes(r)));
                free(reference);
            }
            memset(r->canvas_pixels[1],0x37,display_canvas_bytes(r));
            uint32_t arguments[]={0,1},result=0;r->service_arguments=arguments;
            CHECK(sdl_graphics_dispatch(r,0x8a0,&result));
            CHECK(!memcmp(r->canvas_pixels[0],r->canvas_pixels[1],display_canvas_bytes(r)));
            r->world_projection=0;
            CHECK(display_x(r,0)==0 && display_x(r,480)==display_width(r));
            CHECK(display_y(r,0)==0 && display_y(r,272)==display_height(r));
        }
        free(r->canvas_pixels[0]);free(r->canvas_pixels[1]);r->canvas_pixels[0]=r->canvas_pixels[1]=r->active_pixels=NULL;
    }
    return 0;
}

/** 按下/释放配对、越界、方向键与恢复默认走真实控件事件函数。 */
static int check_control(void)
{
    uint32_t page=0,tab[]={0x10,0x6d,0};
    CHECK(map_view_control_tab_event(tab,&page) && page==1);
    CHECK(map_view_control_tab_event(tab,&page) && page==2);
    CHECK(map_view_control_tab_event(tab,&page) && page==0);
    tab[1]=0x68;CHECK(map_view_control_tab_event(tab,&page) && page==2);
    tab[1]=0x1c;CHECK(!map_view_control_tab_event(tab,&page) && page==2);
    int value=100,pressed=0;uint32_t event[]={1,0,(120u<<16)|340};
    CHECK(map_view_control_event(event,&value,&pressed)); CHECK(value==100 && pressed==2);
    event[0]=2; CHECK(map_view_control_event(event,&value,&pressed)); CHECK(value==125 && !pressed);
    event[0]=0x10;event[1]=0x6a;
    for(int i=0;i<20;++i)CHECK(map_view_control_event(event,&value,&pressed)); CHECK(value==300);
    event[1]=0x69;for(int i=0;i<20;++i)CHECK(map_view_control_event(event,&value,&pressed)); CHECK(value==100);
    event[0]=1;event[2]=(120u<<16)|340;CHECK(map_view_control_event(event,&value,&pressed));
    event[0]=2;event[2]=0;CHECK(map_view_control_event(event,&value,&pressed));CHECK(value==100);
    value=225;event[2]=(170u<<16)|280;CHECK(!map_view_control_event(event,&value,&pressed));CHECK(value==100);
    event[0]=1;event[2]=(140u<<16)|340;CHECK(!map_view_control_event(event,&value,&pressed));
    value=225;event[0]=2;event[2]=(190u<<16)|280;CHECK(!map_view_control_event(event,&value,&pressed));CHECK(value==225);
    return 0;
}

/** 验证视野设置从配置、交互到真实绘制，原 HUD 投影保持独立。 */
int main(void)
{
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    void *data=VirtualAlloc((void *)0x83c00000u,0xe0000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
    CHECK(data==(void *)0x83c00000u);h1_gui=&native_gui;
    if(check_configuration() || check_projection() || check_control())return 1;
    VirtualFree(data,0,MEM_RELEASE);
    puts("PASS map-view config/persistence,4 resolutions,5 view scales,offscreen sprites,canvas copy and UI input");return 0;
}
