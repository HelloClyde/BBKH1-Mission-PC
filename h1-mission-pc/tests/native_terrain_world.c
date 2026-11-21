#include "platform/terrain_world.h"
#include <direct.h>
#include <io.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(v) do { if (!(v)) { fprintf(stderr,"FAIL world %d: %s\n",__LINE__,#v); return 1; } } while (0)

/** 使用已知世界颜色和独立透明水域，检查真实文件采样而非绘制占位。 */
int main(void)
{
    char root[160],textures[180],terrain[180],path[220];
    snprintf(root,sizeof(root),"world-probe-%lu",GetCurrentProcessId());CHECK(!_mkdir(root));
    snprintf(textures,sizeof(textures),"%s/textures",root);CHECK(!_mkdir(textures));
    snprintf(terrain,sizeof(terrain),"%s/terrain",root);CHECK(!_mkdir(terrain));
    snprintf(path,sizeof(path),"%s/world-00741.h1wg",terrain);
    TerrainWorld world={0};CHECK(!terrain_world_select(&world,textures,741,123,16,16,NULL));
    FILE *f=fopen(path,"wb");CHECK(f);
    uint32_t header[11]={0,1,741,123,16,16,2,1088,320,1,0};memcpy(header,"H1WG",4);
    CHECK(fwrite(header,4,11,f)==11);
    for (int y=0;y<320;++y)for(int x=0;x<1088;++x) {
        uint32_t p=0xff000025u|((uint32_t)((3*x+y)&255)<<16)|((uint32_t)((x+5*y)&255)<<8);
        if(x>=400&&x<408&&y>=80&&y<88)p=0;
        CHECK(fwrite(&p,4,1,f)==1);
    }
    fclose(f);memset(&world,0,sizeof(world));
    CHECK(terrain_world_select(&world,textures,741,123,16,16,NULL));
    for(int density=2;density<=6;++density) {
        int complete=0,w=128*density+8,h=64*density+8;
        uint32_t *left=terrain_world_chunk(&world,1,1,density,4,&complete);CHECK(left&&complete);
        uint32_t *right=terrain_world_chunk(&world,2,1,density,4,&complete);CHECK(right&&complete);
        for(int y=0;y<h;++y)for(int x=0;x<8;++x)CHECK(left[y*w+w-8+x]==right[y*w+x]);
        free(right);free(left);
    }
    int complete=1;uint32_t *partial=terrain_world_chunk(&world,1,0,6,4,&complete);
    CHECK(partial&&!complete);
    CHECK(partial[(42*6+4)*(128*6+8)+(201-128)*6+4]==0);free(partial);
    partial=terrain_world_chunk(&world,-2,-2,6,4,&complete);CHECK(partial&&!complete);
    for(int i=0;i<(128*6+8)*(64*6+8);++i)CHECK(!partial[i]);free(partial);
    CHECK(!terrain_world_select(&world,textures,741,124,16,16,NULL));
    CHECK(!terrain_world_chunk(&world,1,1,6,4,&complete));
    CHECK(terrain_world_select(&world,textures,741,123,16,16,NULL));
    f=fopen(path,"r+b");CHECK(f);CHECK(!_chsize(_fileno(f),44));fclose(f);
    memset(&world,0,sizeof(world));CHECK(!terrain_world_select(&world,textures,741,123,16,16,NULL));
    CHECK(!_unlink(path));CHECK(!_rmdir(textures));CHECK(!_rmdir(terrain));CHECK(!_rmdir(root));
    puts("PASS world terrain:5 densities,exact shared borders,water mask,negative bounds,map identity,truncation and missing-file fallback");
    return 0;
}
