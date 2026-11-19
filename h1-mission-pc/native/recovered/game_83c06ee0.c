#include "recovered.h"

uint game_83c06ee0(int param_1)

{
  *(ushort *)(param_1 + 0x4e) = *(ushort *)(param_1 + 0x1e);
  return (uint)*(ushort *)(param_1 + 0x1e);
}
