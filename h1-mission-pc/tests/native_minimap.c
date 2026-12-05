#include "platform/minimap.h"
#include "platform/runtime.h"
#include "platform/fonts.h"
#include <SDL.h>
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(v) do { if(!(v)) { fprintf(stderr,"FAIL minimap %d: %s\n",__LINE__,#v); return 1; } } while(0)

/** SDL 可在批次边界暂时返回空队列，按真实主循环继续轮询已有事件。 */
static int wait_host_event(H1Pc *host,H1PcEvent *event)
{
    uint64_t start=SDL_GetTicks64();
    do {if(h1_pc_poll_event(host,event))return 1;}while(SDL_GetTicks64()-start<1000);
    return 0;
}

/** 按实际宿主事件检查新增 Tab；全部原按键编号保持原位。 */
static int check_tab_host(void)
{
    H1Pc *host=h1_pc_open_window("Minimap input probe",480,272);CHECK(host);
    H1PcEvent event;
    while(h1_pc_poll_event(host,&event)){}
    SDL_Event input;SDL_zero(input);input.type=SDL_KEYDOWN;
    input.key.windowID=SDL_GetWindowID(SDL_GetWindowFromID(1));input.key.keysym.scancode=SDL_SCANCODE_TAB;
    CHECK(SDL_PushEvent(&input)==1);CHECK(wait_host_event(host,&event));
    CHECK(event.type==H1_PC_EVENT_KEY_DOWN && event.key==H1_PC_KEY_TAB);
    CHECK(h1_pc_native_key_down(host,240));
    input.type=SDL_KEYUP;CHECK(SDL_PushEvent(&input)==1);CHECK(wait_host_event(host,&event));
    CHECK(event.type==H1_PC_EVENT_KEY_UP && !h1_pc_native_key_down(host,240));
    h1_pc_close(host);return 0;
}

/** 全分辨率边界、投影稳定、朝向、输入隔离和重建次数均通过真实小地图模块验证。 */
int main(void)
{
    CHECK(!check_tab_host());SdlGameRuntime *r=&g_sdl_runtime;
    char root[128],textures[160],maps[160],file_path[200];
    snprintf(root,sizeof(root),"minimap-probe-%lu",GetCurrentProcessId());CHECK(!_mkdir(root));
    snprintf(textures,sizeof(textures),"%s/textures",root);CHECK(!_mkdir(textures));
    snprintf(maps,sizeof(maps),"%s/minimaps",root);CHECK(!_mkdir(maps));
    snprintf(file_path,sizeof(file_path),"%s/00742.h1mm",maps);
    uint32_t cells[16*32];for(unsigned i=0;i<16*32;++i)cells[i]=1;
    unsigned hash=2166136261u;for(unsigned i=0;i<16*32;++i)hash=(hash^1)*16777619u;
    uint32_t header[11]={0,1,742,741,16,32,hash,544,288,32,20};memcpy(header,"H1MM",4);
    FILE *file=fopen(file_path,"wb");CHECK(file);CHECK(fwrite(header,4,11,file)==11);
    for(unsigned i=0;i<32*20;++i){uint32_t pixel=0xff3579b1;CHECK(fwrite(&pixel,4,1,file)==1);}fclose(file);
    strcpy(r->display.texture_directory,textures);r->trace_log=tmpfile();CHECK(r->trace_log);
    minimap_set_map(r,742,741,16,32,cells);
    const int resolutions[][2]={{480,272},{997,563},{1280,720},{2560,1440}};
    for(unsigned index=0;index<4;++index) {
        int w=resolutions[index][0],h=resolutions[index][1];size_t area=(size_t)w*h;
        r->display.render_width=w;r->display.render_height=h;
        uint32_t *storage=malloc((area+2)*4);CHECK(storage);storage[0]=0xcafebabe;storage[area+1]=0xdeadbeef;
        r->canvas_pixels[0]=storage+1;r->active_pixels=NULL;r->world_projection=1;r->font_height=13;r->foreground_color=0xff2f00;
        int point_x=0,point_y=0;
        for(int view=100;view<=300;view+=100) {
            r->display.map_view_percent=view;
            for(size_t i=0;i<area;++i)storage[i+1]=0x0b1020;
            minimap_draw(r,0,272,144,4,32,16);int x,y;
            CHECK(minimap_project(r,272,144,&x,&y));
            if(view==100){point_x=x;point_y=y;}else CHECK(point_x==x && point_y==y);
            CHECK(storage[(size_t)y*w+x+1]==0xffdc55);
            CHECK(r->world_projection==1 && !r->active_pixels && r->font_height==13 && r->foreground_color==0xff2f00);
            for(int row=0;row<h;++row)for(int column=0;column<w;++column)
                if(column<372*w/480 || column>=476*w/480 || row<4*h/272 || row>=63*h/272)
                    CHECK(storage[(size_t)row*w+column+1]==0x0b1020);
            CHECK(storage[0]==0xcafebabe && storage[area+1]==0xdeadbeef);
            int xmin,ymin,xmax,ymax;CHECK(minimap_project(r,-999,-999,&xmin,&ymin));
            CHECK(minimap_project(r,99999,99999,&xmax,&ymax));CHECK(xmin<x && x<xmax && ymin<y && y<ymax);
            unsigned blue=0;
            for(int row=ymin;row<=ymax;++row)for(int column=xmin;column<=xmax;++column)
                blue+=storage[(size_t)row*w+column+1]==0x3579b1;
            CHECK(blue>(unsigned)((xmax-xmin)*(ymax-ymin))/2);
        }
        for(unsigned direction=0;direction<8;++direction)minimap_draw(r,0,272,144,direction,32,16);
        minimap_begin_markers(r);
        minimap_add_marker(r,MINIMAP_PORTAL,100,90,100,90,100,90);
        minimap_add_marker(r,MINIMAP_BOSS,400,180,-999,-999,99999,99999);
        CHECK(minimap_marker_count(r,MINIMAP_PORTAL)==1 && minimap_marker_count(r,MINIMAP_BOSS)==1);
        minimap_draw(r,0,272,144,4,32,16);
        int portal_x,portal_y,boss_x,boss_y;CHECK(minimap_project(r,100,90,&portal_x,&portal_y));
        CHECK(minimap_project(r,400,180,&boss_x,&boss_y));
        CHECK((storage[(size_t)portal_y*w+portal_x+1]&0xffffff)==0x53e4f0);
        CHECK((storage[(size_t)boss_y*w+boss_x+1]&0xffffff)==0xff655d);
        CHECK(storage[0]==0xcafebabe && storage[area+1]==0xdeadbeef);
        minimap_begin_markers(r);CHECK(!minimap_marker_count(r,MINIMAP_BOSS));
        uint32_t tab_down[3]={0x10,240,0},tab_up[3]={0x12,240,0};
        CHECK(minimap_handle_event(r,tab_down));CHECK(minimap_handle_event(r,tab_up));
        for(size_t i=0;i<area;++i)storage[i+1]=0x0b1020;
        minimap_draw(r,0,272,144,4,32,16);CHECK(storage[(size_t)point_y*w+point_x+1]==0x0b1020);
        CHECK(minimap_handle_event(r,tab_down));
        /* The retired title/footer/sidebar space must return to the world hit area. */
        CHECK(!minimap_handle_event(r,(uint32_t[3]){1,0,(10u<<16)|365u}));
        CHECK(!minimap_handle_event(r,(uint32_t[3]){1,0,(80u<<16)|450u}));
        uint32_t down[3]={1,0,(50u<<16)|400u},up[3]={2,0,(50u<<16)|400u};
        CHECK(minimap_handle_event(r,down));CHECK(minimap_handle_event(r,up));
        down[2]=(50u<<16)|400u;up[2]=(200u<<16)|200u;
        CHECK(minimap_handle_event(r,down));CHECK(minimap_handle_event(r,up));CHECK(!minimap_handle_event(r,up));
        down[2]=up[2]=(5u<<16)|460u;CHECK(minimap_handle_event(r,down));CHECK(minimap_handle_event(r,up));
        CHECK(!minimap_handle_event(r,(uint32_t[3]){1,0,(10u<<16)|440u}));
        CHECK(minimap_handle_event(r,down));CHECK(minimap_handle_event(r,up));
        free(storage);r->canvas_pixels[0]=NULL;
    }
    fflush(r->trace_log);rewind(r->trace_log);unsigned panels=0;char line[256];
    while(fgets(line,sizeof(line),r->trace_log))panels+=strstr(line,"MINIMAP_PANEL build=")!=NULL;
    CHECK(panels==4); /* Movement, eight headings and view changes share one panel per resolution. */
    /* A tall or wide map fits completely; the panel adapts rather than keeping blank bands. */
    r->display.render_width=480;r->display.render_height=272;
    r->canvas_pixels[0]=calloc(480*272,4);CHECK(r->canvas_pixels[0]);
    for(int shape=0;shape<2;++shape) {
        int columns=shape?8:32,rows=shape?64:16;
        int world_width=columns*32+32,world_height=rows*8+32;
        minimap_set_map(r,743,741,columns,rows,cells);
        minimap_draw(r,0,world_width/2,world_height/2,4,0,0);
        int left,top,right,bottom;
        CHECK(minimap_project(r,0,0,&left,&top));CHECK(minimap_project(r,world_width,world_height,&right,&bottom));
        CHECK(right<=472 && left>=376 && top>=8 && bottom<=72);
        CHECK(abs((right-left)*world_height-(bottom-top)*world_width)<=2*(world_width+world_height));
        CHECK(!minimap_handle_event(r,(uint32_t[3]){1,0,(50u<<16)|400u}));
        CHECK(minimap_handle_event(r,(uint32_t[3]){1,0,(10u<<16)|460u}));
        CHECK(minimap_handle_event(r,(uint32_t[3]){2,0,(10u<<16)|460u}));
        memset(r->canvas_pixels[0],0,480*272*4);
    }
    free(r->canvas_pixels[0]);r->canvas_pixels[0]=NULL;
    minimap_set_map(r,742,741,16,32,cells);
    cells[4]|=0x20000000;minimap_set_map(r,742,741,16,32,cells);
    minimap_clear_map(r);int x,y;CHECK(!minimap_project(r,0,0,&x,&y));
    CHECK(!minimap_handle_event(r,(uint32_t[3]){0x10,240,0}));
    // Changed terrain cannot use an old overview; missing/truncated files remain playable.
    cells[4]=2;minimap_set_map(r,742,741,16,32,cells);minimap_clear_map(r);
    file=fopen(file_path,"wb");CHECK(file);CHECK(fwrite(header,4,11,file)==11);fclose(file);
    cells[4]=1;minimap_set_map(r,742,741,16,32,cells);minimap_clear_map(r);
    CHECK(!_unlink(file_path));minimap_set_map(r,743,741,16,32,cells);
    minimap_set_map(r,0,0,0,0,NULL);CHECK(!minimap_project(r,0,0,&x,&y));
    minimap_shutdown(r);sdl_fonts_shutdown(r);fclose(r->trace_log);
    CHECK(!_rmdir(textures));CHECK(!_rmdir(maps));CHECK(!_rmdir(root));
    puts("PASS minimap: Tab,4 resolutions,3 views,8 headings,compact bounds,adaptive aspect,shared cache,click isolation,map lifecycle and stale/truncated/missing fallback");
    return 0;
}
