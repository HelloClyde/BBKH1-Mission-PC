#include "recovered.h"

uint game_83c00bfc(int param_1)

{
  *(ushort *)(param_1 + 0x44) = *(ushort *)(param_1 + 0x24);
  *(undefined2 *)(param_1 + 0x4e) = *(undefined2 *)(param_1 + 0x2e);
  *(undefined2 *)(param_1 + 0x5a) = *(undefined2 *)(param_1 + 0x3a);
  return (uint)*(ushort *)(param_1 + 0x24);
}
