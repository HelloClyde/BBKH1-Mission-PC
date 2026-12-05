/** 直接检查物品接口边界和脚本游标；不启动游戏、加载玩家存档或重放对话。 */
#include "platform/runtime.h"
#include "compat/data_layout.h"
#include "game/items/inventory.h"
#include "game/script/execution.h"
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;
#define CHECK(v) do {if(!(v)){fprintf(stderr,"FAIL inventory bounds %d: %s\n",__LINE__,#v);return 1;}}while(0)
enum { PLAN_ITEM=6828 };
static unsigned checks;

/** 末尾紧邻不可访问页面，所有无效下标必须在第一次读取前返回。 */
static int check_record_boundaries(void)
{
    SYSTEM_INFO info;GetSystemInfo(&info);unsigned page=info.dwPageSize;
    uint8_t *region=VirtualAlloc(NULL,page*3,MEM_RESERVE,PAGE_NOACCESS);CHECK(region);
    uint8_t *memory=VirtualAlloc(region+page,page,MEM_COMMIT,PAGE_READWRITE);CHECK(memory);
    const unsigned capacities[]={1,30,32,51};
    for(unsigned n=0;n<4;++n) {
        unsigned capacity=capacities[n];uint16_t *records=(uint16_t *)(memory+page-capacity*4);
        for(unsigned i=0;i<capacity;++i){records[2*i]=1;records[2*i+1]=6002;}
        uint8_t before[51*4];memcpy(before,records,capacity*4);
        const uint32_t invalid[]={0xfffe,0xffff,capacity,0x10000,UINT32_MAX};
        for(unsigned i=0;i<5;++i) {
            CHECK(!inventory_remove_record_quantity((int)(uintptr_t)records,capacity,invalid[i],PLAN_ITEM,1));
            CHECK(!memcmp(before,records,capacity*4));++checks;
        }
        CHECK(!inventory_remove_record_quantity((int)(uintptr_t)records,capacity,0,PLAN_ITEM,1));
        CHECK(!memcmp(before,records,capacity*4));++checks;
        records[0]=records[1]=0;
        memcpy(before,records,capacity*4);
        CHECK(!inventory_remove_record_quantity((int)(uintptr_t)records,capacity,0,PLAN_ITEM,1));
        CHECK(!memcmp(before,records,capacity*4));++checks;
    }
    CHECK(!inventory_remove_record_quantity(0,51,0,PLAN_ITEM,1));
    CHECK(!inventory_remove_record_quantity(1,0,0,PLAN_ITEM,1));
    CHECK(inventory_find_item_in_records(0,51,PLAN_ITEM)==0xfffe);
    CHECK(inventory_find_empty_record(0,51)==0xffff);
    VirtualFree(region,0,MEM_RELEASE);return 0;
}

/** 所有原容器分支都把空包/满包未找到视为无操作，不改变相邻记录。 */
static int check_container_boundaries(void)
{
    const unsigned kinds[]={1,2,11,12,13,14,15};
    int actor=(int)(uintptr_t)&g_actors_id;
    for(unsigned n=0;n<7;++n) {
        unsigned kind=kinds[n],capacity=inventory_container_capacity(actor,kind);
        uint16_t *records=inventory_container_records(actor,kind);CHECK(records && capacity<=51);
        for(unsigned full=0;full<2;++full) {
            memset(records,0,capacity*4);
            if(full)for(unsigned i=0;i<capacity;++i){records[2*i]=1;records[2*i+1]=6002;}
            uint8_t before[51*4];memcpy(before,records,capacity*4);
            CHECK(!inventory_remove_item_by_id(actor,PLAN_ITEM,kind,1));
            CHECK(!inventory_remove_item_at(actor,0xfffe,PLAN_ITEM,kind,1));
            CHECK(!inventory_remove_item_at(actor,0xffff,PLAN_ITEM,kind,1));
            CHECK(!inventory_remove_item_at(actor,capacity,PLAN_ITEM,kind,1));
            CHECK(!memcmp(before,records,capacity*4));++checks;
        }
        memset(records,0,capacity*4);
    }
    CHECK(!inventory_remove_item_by_id(actor,PLAN_ITEM,0,1));
    CHECK(!inventory_remove_item_at(actor,0,PLAN_ITEM,0,1));
    return 0;
}

/** 提供真实堆接口的空图片缓存，不依赖资源包或窗口来验证记录压缩。 */
static int cache_plan(void)
{
    uint32_t buffer=(*h1_gui->heap_allocate)(64);CHECK(buffer);
    memset((void *)(uintptr_t)buffer,0,64);(&g_resource_buffers)[PLAN_ITEM]=buffer;return 0;
}

/** 正常扣除、数量不足、末槽/空洞压缩和零数量处理保留明确边界。 */
static int check_valid_removal(void)
{
    int actor=(int)(uintptr_t)&g_actors_id;uint16_t *bag=inventory_container_records(actor,1);
    memset(bag,0,51*4);bag[0]=2;bag[1]=PLAN_ITEM;
    CHECK(inventory_remove_item_by_id(actor,PLAN_ITEM,1,1));CHECK(bag[0]==1 && bag[1]==PLAN_ITEM);
    CHECK(!inventory_remove_item_by_id(actor,PLAN_ITEM,1,2));CHECK(bag[0]==1);
    CHECK(!inventory_remove_item_by_id(actor,PLAN_ITEM,1,0));CHECK(bag[0]==1);
    bag[2]=3;bag[3]=6002;CHECK(!cache_plan());
    CHECK(inventory_remove_item_by_id(actor,PLAN_ITEM,1,1));
    CHECK(bag[0]==3 && bag[1]==6002 && !bag[2] && !bag[3]);CHECK(!(&g_resource_buffers)[PLAN_ITEM]);
    memset(bag,0,51*4);bag[100]=1;bag[101]=PLAN_ITEM;CHECK(!cache_plan());
    CHECK(inventory_remove_item_at(actor,50,PLAN_ITEM,1,1));CHECK(!bag[100] && !bag[101]);
    checks+=3;return 0;
}

/** 0x35 是移除计划图，0x03 为停止；缺少道具仍必须推进到下一条指令。 */
static int check_script_continuation(void)
{
    uint8_t instructions[]={0x35,0xac,0x1a,0x03};
    uint16_t *bag=inventory_container_records((int)(uintptr_t)&g_actors_id,1);
    for(unsigned present=0;present<2;++present) {
        memset(bag,0,51*4);if(present){bag[0]=2;bag[1]=PLAN_ITEM;}
        int running=1,cursor=0;g_script_error=0;
        CHECK(script_execute(&running,(int)(uintptr_t)instructions,&cursor));
        CHECK(!running && cursor==4 && !g_script_error);
        CHECK(bag[0]==(present?1:0));++checks;
    }
    return 0;
}

int main(void)
{
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    void *region=VirtualAlloc((void *)0x83c00000u,0xe0000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
    CHECK(region==(void *)0x83c00000u);
    memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);h1_gui=&native_gui;
    CHECK(!check_record_boundaries());CHECK(!check_container_boundaries());
    memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);
    CHECK(!check_valid_removal());CHECK(!check_script_continuation());
    VirtualFree(region,0,MEM_RELEASE);
    printf("PASS inventory: %u boundary/container/quantity/script checks; no game or player save loaded\n",checks);
    return 0;
}
