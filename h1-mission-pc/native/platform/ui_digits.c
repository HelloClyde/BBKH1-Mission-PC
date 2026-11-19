/** @file ui_digits.c 按目标像素密度绘制数字，避免 AI 改写字形或添加噪点。 */
#include "platform/ui_digits.h"
#include <stddef.h>

typedef struct DigitCommand {
    char operation;
    float x1, y1, x2, y2, x3, y3;
} DigitCommand;

typedef struct DigitSegment {
    float x, y, dx, dy, inverse_length_squared;
} DigitSegment;

typedef struct DigitOutline {
    DigitSegment segments[160];
    unsigned count;
} DigitOutline;

#define MOVE(x, y) {'M', 0, 0, 0, 0, x, y}
#define LINE(x, y) {'L', 0, 0, 0, 0, x, y}
#define CURVE(a, b, c, d, e, f) {'C', a, b, c, d, e, f}

/* 全部轮廓位于同一个 8×12 字格，使用统一笔画宽度和基线。无外部字体依赖。 */
static const DigitCommand digit_paths[10][14] = {
    {MOVE(4, 1.25f), CURVE(1.7f, 1.25f, 1.35f, 3.4f, 1.35f, 5.8f),
     CURVE(1.35f, 8.2f, 1.7f, 10.3f, 4, 10.3f),
     CURVE(6.3f, 10.3f, 6.65f, 8.2f, 6.65f, 5.8f),
     CURVE(6.65f, 3.4f, 6.3f, 1.25f, 4, 1.25f)},
    {MOVE(2.15f, 3), LINE(4.1f, 1.25f), LINE(4.1f, 10.3f),
     MOVE(2.1f, 10.3f), LINE(6.1f, 10.3f)},
    {MOVE(1.45f, 3.3f), CURVE(1.6f, 0.5f, 6.6f, 0.5f, 6.6f, 3.25f),
     CURVE(6.6f, 5, 4.65f, 6.35f, 1.4f, 9.75f), LINE(1.4f, 10.3f), LINE(6.65f, 10.3f)},
    {MOVE(1.5f, 2.3f), CURVE(3.3f, 0.4f, 6.5f, 1, 6.5f, 3.2f),
     CURVE(6.5f, 4.65f, 5.4f, 5.55f, 3.6f, 5.55f),
     CURVE(5.7f, 5.55f, 6.65f, 6.5f, 6.65f, 8),
     CURVE(6.65f, 10.6f, 3.1f, 11.15f, 1.4f, 9.25f)},
    {MOVE(5.5f, 10.3f), LINE(5.5f, 1.25f), LINE(1.2f, 7.55f), LINE(6.8f, 7.55f)},
    {MOVE(6.35f, 1.25f), LINE(1.8f, 1.25f), LINE(1.45f, 5.5f),
     CURVE(4.05f, 3.9f, 6.65f, 5.3f, 6.65f, 7.9f),
     CURVE(6.65f, 10.6f, 3.3f, 11.2f, 1.4f, 9.2f)},
    {MOVE(6.1f, 1.55f), CURVE(2.5f, 0.15f, 1.35f, 3.8f, 1.35f, 7.1f),
     CURVE(1.35f, 11.45f, 6.65f, 11.45f, 6.65f, 7.55f),
     CURVE(6.65f, 4.25f, 2.15f, 4.15f, 1.45f, 7)},
    {MOVE(1.2f, 1.25f), LINE(6.8f, 1.25f), LINE(2.85f, 10.3f)},
    {MOVE(4, 5.5f), CURVE(0.7f, 5.5f, 0.7f, 1.25f, 4, 1.25f),
     CURVE(7.3f, 1.25f, 7.3f, 5.5f, 4, 5.5f),
     CURVE(0.45f, 5.5f, 0.45f, 10.3f, 4, 10.3f),
     CURVE(7.55f, 10.3f, 7.55f, 5.5f, 4, 5.5f)},
    {MOVE(6.55f, 4.65f), CURVE(5.85f, 7.65f, 1.35f, 7.6f, 1.35f, 4.15f),
     CURVE(1.35f, 0.1f, 6.65f, 0.1f, 6.65f, 4.6f),
     CURVE(6.65f, 8.1f, 5.4f, 11.4f, 1.95f, 10)},
};
#undef MOVE
#undef LINE
#undef CURVE

/** 预存线段倒数，避免每个抗锯齿采样点执行浮点除法。 */
static void digit_add_segment(DigitOutline *outline, float x, float y, float nx, float ny)
{
    float dx = nx - x, dy = ny - y;
    float length_squared = dx * dx + dy * dy;
    if (length_squared > 0 && outline->count < 160)
        outline->segments[outline->count++] =
            (DigitSegment){x, y, dx, dy, 1 / length_squared};
}

/** 将三次贝塞尔曲线展开为短线段；原始矢量定义不随输出分辨率缩放或漂移。 */
static void digit_outline(unsigned digit, DigitOutline *outline)
{
    float x = 0, y = 0;
    outline->count = 0;
    for (unsigned index = 0; index < 14; ++index) {
        const DigitCommand *command = &digit_paths[digit][index];
        if (!command->operation)
            break;
        if (command->operation == 'C') {
            float start_x = x, start_y = y;
            for (unsigned step = 1; step <= 24; ++step) {
                float t = step / 24.0f, u = 1 - t;
                float a = u * u * u, b = 3 * u * u * t, c = 3 * u * t * t, d = t * t * t;
                float nx = a * start_x + b * command->x1 + c * command->x2 + d * command->x3;
                float ny = a * start_y + b * command->y1 + c * command->y2 + d * command->y3;
                digit_add_segment(outline, x, y, nx, ny);
                x = nx;
                y = ny;
            }
        } else {
            if (command->operation == 'L')
                digit_add_segment(outline, x, y, command->x3, command->y3);
            x = command->x3;
            y = command->y3;
        }
    }
}

/** 判断采样点是否落在统一宽度的圆头笔画内，不依赖纹理或系统字体。 */
static int digit_contains(const DigitOutline *outline, float x, float y)
{
    const float radius_squared = 0.58f * 0.58f;
    for (unsigned index = 0; index < outline->count; ++index) {
        const DigitSegment *segment = &outline->segments[index];
        float px = x - segment->x, py = y - segment->y;
        float t = (px * segment->dx + py * segment->dy) * segment->inverse_length_squared;
        if (t < 0) t = 0;
        if (t > 1) t = 1;
        float dx = px - t * segment->dx, dy = py - t * segment->dy;
        if (dx * dx + dy * dy <= radius_squared)
            return 1;
    }
    return 0;
}

/** 直接以实际尺寸进行 4×4 子像素采样，保留原图集的白／金两套字格及底色。
 * 该函数只在图格缓存首次加载或被逐出后执行，不在每帧逐字重新计算。
 */
void ui_digits_render(uint32_t *pixels, unsigned width, unsigned height)
{
    if (!pixels || !width || !height)
        return;
    DigitOutline outlines[10];
    for (unsigned digit = 0; digit < 10; ++digit)
        digit_outline(digit, &outlines[digit]);
    for (unsigned y = 0; y < height; ++y) {
        for (unsigned x = 0; x < width; ++x) {
            unsigned red = 0, green = 0, blue = 0;
            for (unsigned sy = 0; sy < 4; ++sy) {
                float logical_y = (y + (sy + 0.5f) / 4) * 240 / height;
                unsigned slot = (unsigned)(logical_y / 12);
                if (slot > 19) slot = 19;
                float glyph_y = logical_y - slot * 12;
                for (unsigned sx = 0; sx < 4; ++sx) {
                    float glyph_x = (x + (sx + 0.5f) / 4) * 8 / width;
                    int ink = digit_contains(&outlines[slot % 10], glyph_x, glyph_y);
                    if (slot < 10) {
                        red += ink ? 255 : 0;
                        green += ink ? 255 : 0;
                        blue += ink ? 255 : 0;
                    } else {
                        red += ink ? 254 : 40;
                        green += ink ? 204 : 20;
                        blue += 0;
                    }
                }
            }
            pixels[(size_t)y * width + x] = 0xff000000u | ((red + 8) / 16 << 16) |
                                           ((green + 8) / 16 << 8) | ((blue + 8) / 16);
        }
    }
}
