#include "recovered.h"

uint game_83c2a8cc(int param_1,uint param_2)

{
  bool bVar1;

  bVar1 = *(char *)(param_1 + 0x1a) == '\x02';
  if (bVar1) {
    game_83c0d060(*(uint *)(param_1 + 0x20),(uint)(&DAT_83cc6620 + (param_2 & 0xffff) * 0x3ec),'\x01'
                );
  }
  return (uint)bVar1;
}
