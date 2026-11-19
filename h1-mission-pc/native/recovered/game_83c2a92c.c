#include "recovered.h"

uint game_83c2a92c(int param_1,uint param_2)

{
  bool bVar1;

  bVar1 = *(char *)(param_1 + 0x1a) == '\x01';
  if (bVar1) {
    game_83c0be78(*(uint *)(param_1 + 0x20),(uint)(&DAT_83caa9b0 + (param_2 & 0xffff) * 0xd4),'\x01')
    ;
  }
  return (uint)bVar1;
}
