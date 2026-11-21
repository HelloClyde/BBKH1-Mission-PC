/** 直接验证实际排序实现，覆盖超过半个数组的遍历、依赖和反复移动重排。 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../native/game/world/render_order.c"

SdlGameRuntime g_sdl_runtime;

#define CHECK(test) do { if (!(test)) { fprintf(stderr, "FAIL %d: %s\n", __LINE__, #test); return 1; } } while (0)
#define OBJECTS 237

/** 为基础排序插入的临时快照提供普通原生堆。 */
static uint32_t test_allocate(uint32_t size) { return (uint32_t)malloc(size); }
/** 释放排序插入临时快照。 */
static uint32_t test_release(uint32_t address) { free((void *)address); return 1; }
/** 测试中的算术异常直接失败，不能伪造绘制完成。 */
void native_trap(unsigned reason) { fprintf(stderr, "Trap %u\n", reason); abort(); }

/* 本探针只调用真实排序逻辑；若意外进入绘图或音频，立即失败。
 * 图像输出另由实际游戏行走回归检查，不能在此用空绘制伪造成功。 */
uint32_t world_draw_sprite_group(uint16_t resource_id, short x, short y, uint16_t frame_index,
                                 uint32_t canvas) { abort(); }
/** 本排序探针不执行地图坐标绘制路径。 */
uint32_t map_tile_to_world(int column, short row, short *x, short *y) { abort(); }
/** 本排序探针不执行音频；误调用立即失败。 */
uint32_t audio_update_world_effects(int state, short position) { abort(); }
/** 本排序探针不查询图像，避免用占位图像掩盖逻辑错误。 */
uint32_t image_count_grid_frames(uint32_t id, uint32_t width, uint32_t height,
                                 uint32_t flags) { abort(); }
/** 真正图像合成由游戏行走测试验证，此处禁止调用。 */
uint32_t image_frame_draw(uint32_t id, uint16_t width, uint16_t height, uint32_t index,
                          short x, short y, uint32_t canvas, uint32_t flags) { abort(); }
/** 真正透明合成由游戏行走测试验证，此处禁止调用。 */
uint32_t image_frame_draw_blended(uint32_t id, uint16_t width, uint16_t height, uint32_t index,
                                  short x, short y, uint32_t canvas, uint32_t flags,
                                  uint32_t opacity) { abort(); }

/** 每一轮使用生产代码的帧重置规则，核对每个活跃对象只返回一次。 */
static int check_frame(void)
{
    unsigned seen[OBJECTS] = {0};
    memset(g_render_dependency_visits, 0, OBJECTS);
    g_render_pending_count = 0;
    short cursor = 0;
    int object, count = 0;
    while ((object = render_order_next_object(&cursor)) != -1) {
        CHECK(object >= 0 && object < OBJECTS);
        CHECK(!seen[object]++);
        ++count;
    }
    CHECK(count == OBJECTS && !g_render_pending_count);
    for (unsigned index = 0; index < OBJECTS; ++index) CHECK(seen[index] == 1);
    return 0;
}

/** 构造与实际光明城相同数量的对象，执行遍历、依赖和移动重排。 */
int main(void)
{
    void *region = VirtualAlloc((void *)0x83c00000u, 0xe0000,
                               MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    CHECK(region == (void *)0x83c00000u);
    H1GuiApi gui = {0};
    gui.heap_allocate = test_allocate;
    gui.heap_release = test_release;
    h1_gui = &gui;
    short *sorted = malloc(512 * sizeof(short));
    uint8_t *records = calloc(OBJECTS, 20);
    uint8_t *visits = calloc(OBJECTS, 1);
    short *pending = calloc(OBJECTS, sizeof(short));
    short edges[2] = {0, -1};
    CHECK(sorted && records && visits && pending);
    for (unsigned index = 0; index < 512; ++index) sorted[index] = 0;
    sorted[300] = 0x1234;
    for (unsigned index = 0; index < OBJECTS; ++index) {
        sorted[index] = index;
        *(short *)(records + index*20 + 2) = index;
        *(short *)(records + index*20 + 4) = -1;
        *(short *)(records + index*20 + 6) = -1;
        records[index*20 + 10] = 1;
    }
    g_render_sorted_objects = sorted;
    g_render_sorted_count = OBJECTS;
    g_render_objects = (int)records;
    g_render_object_count = OBJECTS;
    g_render_object_capacity = OBJECTS;
    g_render_dependency_visits = visits;
    g_render_pending_objects = (int)pending;
    g_render_edges = (int)edges;
    g_render_edge_capacity = 1;
    CHECK(!check_frame());

    /* 对象 0 要等对象 1 完成；不能丢掉之前进入待定队列的对象 0。 */
    records[11] = 1;
    *(short *)(records + 20 + 4) = 0;
    CHECK(!check_frame());
    records[11] = 0;
    *(short *)(records + 20 + 4) = -1;

    for (unsigned frame = 0; frame < 100; ++frame) {
        short moved = frame * 17 % OBJECTS;
        render_order_remove_sorted(moved);
        CHECK(g_render_sorted_count == OBJECTS - 1);
        *(short *)(records + moved*20) = frame * 7 % 11;
        *(short *)(records + moved*20 + 2) = frame * 43 % 257;
        render_order_insert_sorted(moved);
        CHECK(g_render_sorted_count == OBJECTS);
        for (unsigned guard = OBJECTS; guard < 512; ++guard)
            CHECK(sorted[guard] == (guard == 300 ? 0x1234 : 0));
        CHECK(!check_frame());
    }
    render_order_remove_sorted(-1);
    CHECK(g_render_sorted_count == OBJECTS);
    printf("PASS 237 objects, reverse dependency, 100 moves and reorders: 24174 visits\n");
    free(sorted); free(records); free(visits); free(pending);
    VirtualFree(region, 0, MEM_RELEASE);
    return 0;
}
