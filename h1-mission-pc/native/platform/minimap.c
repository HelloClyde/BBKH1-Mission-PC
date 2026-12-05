#include "platform/asset_file.h"
#include "platform/minimap.h"
#include "platform/runtime.h"
#include "platform/map_view.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { MAP_MAX_WIDTH=96, MAP_MAX_HEIGHT=64, PANEL_PADDING=4, PANEL_MARGIN=4,
       FRAME_WIDTH=116, FRAME_HEIGHT=92, FRAME_CORNER=8, HOST_TAB=240 };
typedef struct MinimapLayout { int x,y,width,height; } MinimapLayout;
typedef struct MinimapMarker { unsigned kind; int x,y,left,top,right,bottom; } MinimapMarker;
typedef struct MinimapState {
    unsigned map_id, terrain_id, columns, rows, map_hash;
    int world_width, world_height, width, height, available, collapsed, pointer_captured;
    uint32_t *pixels, *frame, *panel;
    int frame_checked, frame_width, frame_height;
    int panel_width, panel_height, panel_x, panel_y, render_width, render_height;
    int map_x, map_y, map_width, map_height;
    unsigned panel_builds;
    unsigned marker_count;
    MinimapMarker markers[70];
} MinimapState;

/** 只刷新有界标记数组，底图纹理不随敌人移动重建。 */
void minimap_begin_markers(SdlGameRuntime *runtime)
{
    MinimapState *state=runtime->minimap;
    if(state)state->marker_count=0;
}

/** 场景提供真实世界坐标；不允许标记容量或无效类型影响地图渲染。 */
void minimap_add_marker(SdlGameRuntime *runtime,unsigned kind,int x,int y,int left,int top,int right,int bottom)
{
    MinimapState *state=runtime->minimap;
    if(!state || !state->available || state->marker_count>=70 || (kind!=MINIMAP_PORTAL && kind!=MINIMAP_BOSS))return;
    state->markers[state->marker_count++]=(MinimapMarker){kind,x,y,left,top,right,bottom};
}

/** 保持测试读取与绘制使用同一份快照。 */
unsigned minimap_marker_count(const SdlGameRuntime *runtime,unsigned kind)
{
    const MinimapState *state=runtime->minimap;unsigned count=0;
    if(state)for(unsigned i=0;i<state->marker_count;++i)count+=state->markers[i].kind==kind;
    return count;
}

/** 在合法世界边界夹紧，所有标记和视野框共用同一投影。 */
static int minimap_clamp(int value, int low, int high)
{ return value<low?low:value>high?high:value; }

/** 框紧贴等比全图，移除旧标题/页脚空栏；绘制与鼠标共用逻辑坐标。 */
static MinimapLayout minimap_layout(const MinimapState *state,int collapsed)
{
    MinimapLayout layout;
    if(collapsed) {layout.width=20;layout.height=10;}
    else {
        double scale=fmin((double)MAP_MAX_WIDTH/state->world_width,(double)MAP_MAX_HEIGHT/state->world_height);
        layout.width=minimap_clamp((int)ceil(state->world_width*scale),1,MAP_MAX_WIDTH)+2*PANEL_PADDING;
        layout.height=minimap_clamp((int)ceil(state->world_height*scale),1,MAP_MAX_HEIGHT)+2*PANEL_PADDING;
    }
    layout.x=480-PANEL_MARGIN-layout.width;layout.y=PANEL_MARGIN;
    return layout;
}

/** 合成边框 alpha，不修改原游戏画布的颜色属性。 */
static uint32_t minimap_blend(uint32_t foreground, uint32_t background, unsigned alpha)
{
    uint32_t result=0;
    for(unsigned shift=0;shift<24;shift+=8)
        result|=((((foreground>>shift)&255)*alpha+((background>>shift)&255)*(255-alpha)+127)/255)<<shift;
    return result;
}

/** 读取独立的原 HUD 金色边框；缺失时保留可用的金色线框回退。 */
static void minimap_load_frame(MinimapState *state)
{
    if(state->frame_checked)return;
    state->frame_checked=1;
    AssetFile *stream=asset_file_open("data/ui/minimap-frame.h1tx","rb");
    if(!stream)return;
    uint32_t header[8];
    int valid=asset_file_read(header,4,8,stream)==8 && !memcmp(header,"H1TX",4) && header[1]==1 &&
        header[2]==FRAME_WIDTH && header[3]==FRAME_HEIGHT && header[4]>0 && header[4]<=1024 &&
        header[5]>0 && header[5]<=1024 && header[6]==1 && header[7]==1;
    if(valid) {
        size_t bytes=(size_t)header[4]*header[5]*4;
        uint32_t *pixels=malloc(bytes);
        if(pixels && asset_file_read(pixels,1,bytes,stream)==bytes && asset_file_getc(stream)==EOF) {
            state->frame=pixels;state->frame_width=header[4];state->frame_height=header[5];
        } else free(pixels);
    }
    asset_file_close(stream);
}

/** 九宫格轴映射只伸缩金边中段，紧凑面板仍保留原 HUD 角饰的比例。 */
static int minimap_frame_axis(int position,int length,int source_length,int source_corner,int corner)
{
    if(corner>length/2)corner=length/2;
    if(corner<1 || source_corner<1)return position*source_length/length;
    if(position<corner)return position*source_corner/corner;
    if(position>=length-corner)return source_length-source_corner+(position-length+corner)*source_corner/corner;
    return source_corner+(position-corner)*(source_length-2*source_corner)/(length-2*corner);
}

/** 同一原版金框用于展开与收起状态，不生成新素材或拉长角饰。 */
static uint32_t minimap_frame_pixel(const MinimapState *state,int x,int y,int width,int height,int render_width,int render_height)
{
    if(!state->frame)return (x<2 || x>=width-2 || y<2 || y>=height-2)?0xffbd8a32:0;
    int sx=minimap_frame_axis(x,width,state->frame_width,state->frame_width*FRAME_CORNER/FRAME_WIDTH,
                             FRAME_CORNER*render_width/480);
    int sy=minimap_frame_axis(y,height,state->frame_height,state->frame_height*FRAME_CORNER/FRAME_HEIGHT,
                             FRAME_CORNER*render_height/272);
    return state->frame[(size_t)sy*state->frame_width+sx];
}

/** 仅接受与当前原地图完全绑定的缩略图，截断或旧布局安全回退。 */
static int minimap_load_overview(SdlGameRuntime *runtime, MinimapState *state)
{
    char path[512];
    snprintf(path,sizeof(path),"%s/../minimaps/%05u.h1mm",runtime->display.texture_directory[0]?
        runtime->display.texture_directory:"data/textures",state->map_id);
    AssetFile *stream=asset_file_open(path,"rb");if(!stream)return 0;
    uint32_t header[11];
    int valid=asset_file_read(header,4,11,stream)==11 && !memcmp(header,"H1MM",4) && header[1]==1 &&
        header[2]==state->map_id && header[3]==state->terrain_id && header[4]==state->columns &&
        header[5]==state->rows && header[6]==state->map_hash && header[7]==(unsigned)state->world_width &&
        header[8]==(unsigned)state->world_height && header[9]>0 && header[9]<=1024 && header[10]>0 && header[10]<=1024;
    if(valid) {
        size_t bytes=(size_t)header[9]*header[10]*4;
        uint32_t *pixels=malloc(bytes);
        if(pixels && asset_file_read(pixels,1,bytes,stream)==bytes && asset_file_getc(stream)==EOF) {
            state->pixels=pixels;state->width=header[9];state->height=header[10];
        } else {free(pixels);valid=0;}
    }
    asset_file_close(stream);return valid;
}

/** 无预制文件或剧情改图时，依照真实格子生成可通行/阻挡简图，不展示过期底图。 */
static void minimap_fallback(MinimapState *state, const uint32_t *cells)
{
    state->width=320;state->height=200;
    state->pixels=malloc((size_t)state->width*state->height*4);
    if(!state->pixels)return;
    for(int y=0;y<state->height;++y)for(int x=0;x<state->width;++x) {
        double wx=(x+.5)*state->world_width/state->width, wy=(y+.5)*state->world_height/state->height;
        int a=(int)floor(wx/64+wy/32-.5), b=(int)floor(-wx/64+wy/32+.5);
        int column=a-b,row=2*(a+b);uint32_t color=0x1e1b13;
        if(column>=0 && column<(int)state->columns && row>=0 && row<(int)state->rows) {
            uint32_t cell=cells[row*state->columns+column];
            if(cell&0x7fff)color=(cell&0x80008000u)?0x514a37:0x9c986c;
        }
        state->pixels[y*state->width+x]=color;
    }
}

/** 地形编号参与身份，动态人物占位不参与，切图时只保留当前一张小图。 */
void minimap_set_map(SdlGameRuntime *runtime, unsigned map_id, unsigned terrain_id,
                     unsigned columns, unsigned rows, const uint32_t *cells)
{
    if(!cells || !columns || !rows || columns>1024 || rows>4096 || (uint64_t)columns*rows>1048576) {
        minimap_clear_map(runtime);return;
    }
    if(!runtime->minimap)runtime->minimap=calloc(1,sizeof(MinimapState));
    MinimapState *state=runtime->minimap;if(!state)return;
    unsigned hash=2166136261u;
    for(size_t index=0;index<(size_t)columns*rows;++index)hash=(hash^(cells[index]&0x7fff))*16777619u;
    if(state->available && state->map_id==map_id && state->terrain_id==terrain_id && state->columns==columns &&
       state->rows==rows && state->map_hash==hash)return;
    free(state->pixels);free(state->panel);state->pixels=state->panel=NULL;state->marker_count=0;
    state->map_id=map_id;state->terrain_id=terrain_id;state->columns=columns;state->rows=rows;state->map_hash=hash;
    state->world_width=columns*32+32;state->world_height=rows*8+32;
    int prebuilt=minimap_load_overview(runtime,state);
    if(!prebuilt)minimap_fallback(state,cells);
    state->available=state->pixels!=NULL;
    if(runtime->trace_log)fprintf(runtime->trace_log,"MINIMAP_MAP id=%u terrain=%u world=%dx%d overview=%dx%d source=%s bytes=%u\n",
        map_id,terrain_id,state->world_width,state->world_height,state->width,state->height,prebuilt?"artwork":"geometry",state->width*state->height*4);
}

/** 按实际画布缓存面板底图；地图朝向和纵横比保持不变，不随地图视野缩放。 */
static int minimap_prepare_panel(SdlGameRuntime *runtime, MinimapState *state)
{
    int width=display_width(runtime),height=display_height(runtime);
    MinimapLayout layout=minimap_layout(state,0);
    int panel_width=(layout.x+layout.width)*width/480-layout.x*width/480;
    int panel_height=(layout.y+layout.height)*height/272-layout.y*height/272;
    if(panel_width<1 || panel_height<1)return 0;
    if(state->panel && state->render_width==width && state->render_height==height)return 1;
    free(state->panel);state->panel=malloc((size_t)panel_width*panel_height*4);if(!state->panel)return 0;
    state->panel_width=panel_width;state->panel_height=panel_height;state->panel_x=layout.x*width/480;state->panel_y=layout.y*height/272;
    state->render_width=width;state->render_height=height;
    state->map_x=(layout.x+PANEL_PADDING)*width/480-state->panel_x;
    state->map_y=(layout.y+PANEL_PADDING)*height/272-state->panel_y;
    int area_width=(layout.x+layout.width-PANEL_PADDING)*width/480-state->panel_x-state->map_x;
    int area_height=(layout.y+layout.height-PANEL_PADDING)*height/272-state->panel_y-state->map_y;
    double scale=fmin((double)area_width/state->world_width,(double)area_height/state->world_height);
    state->map_width=(int)(state->world_width*scale);state->map_height=(int)(state->world_height*scale);
    if(state->map_width<1)state->map_width=1;
    if(state->map_height<1)state->map_height=1;
    state->map_x+=(area_width-state->map_width)/2;state->map_y+=(area_height-state->map_height)/2;
    minimap_load_frame(state);
    for(int y=0;y<panel_height;++y)for(int x=0;x<panel_width;++x) {
        uint32_t color=0x20190f;
        int mx=x-state->map_x,my=y-state->map_y;
        if(mx>=0 && mx<state->map_width && my>=0 && my<state->map_height)
            color=state->pixels[(size_t)(my*state->height/state->map_height)*state->width+mx*state->width/state->map_width]&0xffffff;
        uint32_t frame=minimap_frame_pixel(state,x,y,panel_width,panel_height,width,height);
        color=minimap_blend(frame,color,frame>>24);
        state->panel[y*panel_width+x]=color;
    }
    state->panel_builds++;
    if(runtime->trace_log)fprintf(runtime->trace_log,"MINIMAP_PANEL build=%u pixels=%dx%d map=%d,%d,%d,%d frame=%s\n",state->panel_builds,
        panel_width,panel_height,state->map_x,state->map_y,state->map_width,state->map_height,state->frame?"HUD11":"fallback");
    return 1;
}

/** 使用与静态地图相同的比例定位玩家，扩大视野时标记不会漂移。 */
int minimap_project(const SdlGameRuntime *runtime,int world_x,int world_y,int *x,int *y)
{
    const MinimapState *state=runtime->minimap;if(!state || !state->panel)return 0;
    *x=state->panel_x+state->map_x+(int)((int64_t)minimap_clamp(world_x,0,state->world_width-1)*state->map_width/state->world_width);
    *y=state->panel_y+state->map_y+(int)((int64_t)minimap_clamp(world_y,0,state->world_height-1)*state->map_height/state->world_height);
    return 1;
}

/** 画布范围内的单点；视野框、箭头不会写出小地图区域。 */
static void minimap_pixel(SdlGameRuntime *runtime,int x,int y,uint32_t color)
{
    MinimapState *state=runtime->minimap;
    if(x>=state->panel_x+state->map_x && x<state->panel_x+state->map_x+state->map_width &&
       y>=state->panel_y+state->map_y && y<state->panel_y+state->map_y+state->map_height)
        runtime->active_pixels[(size_t)y*display_width(runtime)+x]=color | (runtime->gpu_overlay ? 0xff000000u : 0);
}

/** 用同一条整数线画视野轮廓，保持高分辨率下的线宽可读。 */
static void minimap_line(SdlGameRuntime *runtime,int x0,int y0,int x1,int y1,uint32_t color,int radius)
{
    int dx=abs(x1-x0),sx=x0<x1?1:-1,dy=-abs(y1-y0),sy=y0<y1?1:-1,error=dx+dy;
    for(;;) {
        for(int oy=-radius;oy<=radius;++oy)for(int ox=-radius;ox<=radius;++ox)minimap_pixel(runtime,x0+ox,y0+oy,color);
        if(x0==x1 && y0==y1)break;
        int twice=2*error;if(twice>=dy){error+=dy;x0+=sx;}if(twice<=dx){error+=dx;y0+=sy;}
    }
}

/** 青色菱形为传送阵，红色范围和红点为活 Boss；所有像素经小地图边界裁剪。 */
static void minimap_draw_markers(SdlGameRuntime *runtime,MinimapState *state)
{
    int size=display_width(runtime)*3/480;if(size<3)size=3;
    for(unsigned i=0;i<state->marker_count;++i) {
        const MinimapMarker *marker=&state->markers[i];int x,y,left,top,right,bottom;
        minimap_project(runtime,marker->x,marker->y,&x,&y);
        if(marker->kind==MINIMAP_BOSS && marker->left<marker->right && marker->top<marker->bottom) {
            minimap_project(runtime,marker->left,marker->top,&left,&top);
            minimap_project(runtime,marker->right,marker->bottom,&right,&bottom);
            for(int py=top;py<=bottom;++py)for(int px=left;px<=right;++px) {
                uint32_t background=runtime->active_pixels[(size_t)py*display_width(runtime)+px];
                minimap_pixel(runtime,px,py,minimap_blend(0xd92835,background,38));
            }
            int radius=display_width(runtime)>=1920?1:0;
            minimap_line(runtime,left,top,right,top,0xf06459,radius);
            minimap_line(runtime,right,top,right,bottom,0xf06459,radius);
            minimap_line(runtime,right,bottom,left,bottom,0xf06459,radius);
            minimap_line(runtime,left,bottom,left,top,0xf06459,radius);
        }
    }
    /* 先画所有活动范围，再画位置图标，防止范围色盖住传送阵。 */
    for(unsigned i=0;i<state->marker_count;++i) {
        const MinimapMarker *marker=&state->markers[i];int x,y;
        minimap_project(runtime,marker->x,marker->y,&x,&y);
        for(int py=-size;py<=size;++py)for(int px=-size;px<=size;++px) {
            int distance=abs(px)+abs(py);
            if(distance>size)continue;
            uint32_t color=marker->kind==MINIMAP_PORTAL?0x53e4f0:0xff655d;
            if(distance>=size-1)color=0x17130f;
            minimap_pixel(runtime,x+px,y+py,color);
        }
    }
    if(runtime->trace_log && getenv("H1_TRACE_MINIMAP"))fprintf(runtime->trace_log,
        "MINIMAP_MARKERS map=%u portals=%u bosses=%u\n",state->map_id,
        minimap_marker_count(runtime,MINIMAP_PORTAL),minimap_marker_count(runtime,MINIMAP_BOSS));
}

/** 叠加当前世界视野和八方向玩家箭头，只移动标记，不重建静态底图。 */
void minimap_draw(SdlGameRuntime *runtime,unsigned canvas,int player_x,int player_y,unsigned direction,int camera_x,int camera_y)
{
    MinimapState *state=runtime->minimap;
    if(!state || !state->available || canvas>=64 || !runtime->canvas_pixels[canvas])return;
    int previous_projection=runtime->world_projection;uint32_t *previous_pixels=runtime->active_pixels;
    runtime->world_projection=0;runtime->active_pixels=runtime->canvas_pixels[canvas];
    if(state->collapsed) {
        MinimapLayout layout=minimap_layout(state,1);
        int left=display_x(runtime,layout.x),right=display_x(runtime,layout.x+layout.width);
        int top=display_y(runtime,layout.y),bottom=display_y(runtime,layout.y+layout.height);
        minimap_load_frame(state);
        for(int y=top;y<bottom;++y)for(int x=left;x<right;++x) {
            uint32_t frame=minimap_frame_pixel(state,x-left,y-top,right-left,bottom-top,display_width(runtime),display_height(runtime));
            runtime->active_pixels[(size_t)y*display_width(runtime)+x]=minimap_blend(frame,0x20190f,frame>>24) |
                (runtime->gpu_overlay ? 0xff000000u : 0);
        }
        goto restore;
    }
    if(!minimap_prepare_panel(runtime,state))goto restore;
    for(int y=0;y<state->panel_height;++y)memcpy(runtime->active_pixels+(size_t)(state->panel_y+y)*display_width(runtime)+state->panel_x,
        state->panel+(size_t)y*state->panel_width,state->panel_width*4);
    if(runtime->gpu_overlay)
        for(int y=0;y<state->panel_height;++y)for(int x=0;x<state->panel_width;++x)
            runtime->active_pixels[(size_t)(state->panel_y+y)*display_width(runtime)+state->panel_x+x]|=0xff000000u;
    minimap_draw_markers(runtime,state);
    int left,top,right,bottom,px,py;
    minimap_project(runtime,camera_x+map_view_left(runtime),camera_y+map_view_top(runtime),&left,&top);
    minimap_project(runtime,camera_x+map_view_right(runtime),camera_y+map_view_bottom(runtime),&right,&bottom);
    int radius=display_width(runtime)>=1920?1:0;
    minimap_line(runtime,left,top,right,top,0xf3d17e,radius);minimap_line(runtime,right,top,right,bottom,0xf3d17e,radius);
    minimap_line(runtime,right,bottom,left,bottom,0xf3d17e,radius);minimap_line(runtime,left,bottom,left,top,0xf3d17e,radius);
    minimap_project(runtime,player_x,player_y,&px,&py);
    static const double vectors[8][2]={{0,1},{-.894,.447},{-1,0},{-.894,-.447},{0,-1},{.894,-.447},{1,0},{.894,.447}};
    double dx=vectors[direction%8][0],dy=vectors[direction%8][1];
    int size=display_width(runtime)*3/480;if(size<3)size=3;
    for(int y=-size;y<=size;++y)for(int x=-size;x<=size;++x) {
        double forward=x*dx+y*dy,side=fabs(-x*dy+y*dx);
        if(forward>=-size*.55 && forward<=size && side<=(size-forward)*.52)
            minimap_pixel(runtime,px+x,py+y,side>(size-forward)*.52-1.5?0x21190a:0xffdc55);
    }
    if(runtime->trace_log && getenv("H1_TRACE_MINIMAP"))fprintf(runtime->trace_log,
        "MINIMAP_PLAYER map=%u world=%d,%d direction=%u pixel=%d,%d view=%d,%d,%d,%d builds=%u\n",
        state->map_id,player_x,player_y,direction,px,py,left,top,right,bottom,state->panel_builds);
restore:
    runtime->active_pixels=previous_pixels;runtime->world_projection=previous_projection;
}

/** 只消费小地图自己的输入；折叠后原地图区域重新可点击。 */
int minimap_handle_event(SdlGameRuntime *runtime,const uint32_t event[3])
{
    MinimapState *state=runtime->minimap;if(!state || !state->available)return 0;
    if((event[0]==0x10 || event[0]==0x12) && event[1]==HOST_TAB) {
        if(event[0]==0x10)state->collapsed=!state->collapsed;
        if(runtime->trace_log)fprintf(runtime->trace_log,"MINIMAP_TOGGLE collapsed=%d input=Tab\n",state->collapsed);
        return 1;
    }
    if(event[0]!=1 && event[0]!=2)return 0;
    int x=(int16_t)event[2],y=(int16_t)(event[2]>>16);
    MinimapLayout layout=minimap_layout(state,state->collapsed);
    int inside=x>=layout.x && x<layout.x+layout.width && y>=layout.y && y<layout.y+layout.height;
    if(event[0]==1 && inside){state->pointer_captured=1;return 1;}
    if(event[0]==2 && state->pointer_captured) {
        state->pointer_captured=0;
        if(inside && (state->collapsed || y<layout.y+PANEL_PADDING))state->collapsed=!state->collapsed;
        return 1;
    }
    return inside;
}

/** 与运行时关闭同步释放缓存，不向原存档追加宿主字段。 */
void minimap_shutdown(SdlGameRuntime *runtime)
{
    MinimapState *state=runtime->minimap;if(!state)return;
    free(state->pixels);free(state->frame);free(state->panel);free(state);runtime->minimap=NULL;
}

/** 不让切图或回到标题菜单后复用上一张地图；折叠偏好保留在当前进程。 */
void minimap_clear_map(SdlGameRuntime *runtime)
{
    MinimapState *state=runtime->minimap;if(!state)return;
    free(state->pixels);free(state->panel);state->pixels=state->panel=NULL;
    state->available=0;state->pointer_captured=0;state->marker_count=0;
}
