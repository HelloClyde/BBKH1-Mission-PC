# 代码绘制的界面预览

`digits-2k.png` 为原生 C 数字探针在 2560×1440 绘图密度下导出的真实像素，尺寸 43×1271。上半部白色 0～9，下半部金色 0～9。

游戏直接调用 [ui_digits.c](../../h1-mission-pc/native/platform/ui_digits.c)，不读取这张 PNG。它用于查看和比较；字形、配色修改及验证方法见 [C 数字说明](../../docs/ui-digits.md)。
