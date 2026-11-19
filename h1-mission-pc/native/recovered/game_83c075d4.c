#include "recovered.h"

uint game_83c075d4(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 0x8e) = param_2;
  *(byte *)(param_1 + 0xaa) = *(byte *)(param_1 + 0xaa) | 1;
  *(undefined1 *)(param_1 + 0x8c) = 1;
  *(undefined1 *)(param_1 + 0x88) = 0;
  *(undefined1 *)(param_1 + 0x8a) = 0;
  *(undefined1 *)(param_1 + 0x8b) = 1;
  *(undefined2 *)(param_1 + 0xae) = 0;
  *(undefined2 *)(param_1 + 0xb0) = 0;
  *(undefined1 *)(param_1 + 0x89) = 0;
  return 1;
}
