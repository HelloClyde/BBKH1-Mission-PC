#include "recovered.h"

uint game_83c684a0(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[64];
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;











  (*(uint *)(native_locals+32)) = param_1;
  (*(uint *)(native_locals+36)) = param_2;
  game_83c69b30(&(*(uint *)(native_locals+32)),&(*(uint *)(native_locals+0)));
  game_83c69b30(&(*(uint *)(native_locals+36)),&(*(uint *)(native_locals+16)));
  puVar4 = &(*(uint *)(native_locals+0));
  if (((*(uint *)(native_locals+0)) < 2) || (puVar4 = &(*(uint *)(native_locals+16)), (*(uint *)(native_locals+16)) < 2)) goto LAB_83c68538;
  (*(uint *)(native_locals+4)) = (*(uint *)(native_locals+4)) ^ (*(uint *)(native_locals+20));
  if (((*(uint *)(native_locals+0)) == 4) || ((*(uint *)(native_locals+0)) == 2)) {
    puVar4 = (uint *)&DAT_83c79030;
    uVar2 = (*(uint *)(native_locals+12));
    if ((*(uint *)(native_locals+0)) == (*(uint *)(native_locals+16))) goto LAB_83c68538;
  }
  else {
    if ((*(uint *)(native_locals+16)) == 4) {
      (*(uint *)(native_locals+12)) = 0;
      (*(int *)(native_locals+8)) = 0;
      puVar4 = &(*(uint *)(native_locals+0));
      goto LAB_83c68538;
    }
    if ((*(uint *)(native_locals+16)) == 2) {
      (*(uint *)(native_locals+0)) = 4;
      puVar4 = &(*(uint *)(native_locals+0));
      goto LAB_83c68538;
    }
    (*(int *)(native_locals+8)) = (*(int *)(native_locals+8)) - (*(int *)(native_locals+24));
    bVar1 = false;
    if ((*(uint *)(native_locals+12)) < (*(uint *)(native_locals+28))) {
      (*(int *)(native_locals+8)) = (*(int *)(native_locals+8)) + -1;
      (*(uint *)(native_locals+12)) = (*(uint *)(native_locals+12)) << 1;
      bVar1 = (*(uint *)(native_locals+12)) < (*(uint *)(native_locals+28));
    }
    uVar3 = 0x40000000;
    uVar2 = 0;
    do {
      if (!bVar1) {
        uVar2 = uVar2 | uVar3;
        (*(uint *)(native_locals+12)) = (*(uint *)(native_locals+12)) - (*(uint *)(native_locals+28));
      }
      (*(uint *)(native_locals+12)) = (*(uint *)(native_locals+12)) << 1;
      uVar3 = uVar3 >> 1;
      bVar1 = (*(uint *)(native_locals+12)) < (*(uint *)(native_locals+28));
    } while (uVar3 != 0);
    if (((uVar2 & 0x7f) == 0x40) && (((uVar2 & 0x80) != 0 || ((*(uint *)(native_locals+12)) != 0)))) {
      uVar2 = uVar2 + 0x40;
    }
  }
  (*(uint *)(native_locals+12)) = uVar2;
  puVar4 = &(*(uint *)(native_locals+0));
LAB_83c68538:
  uVar2 = game_83c699c0(puVar4);
  return uVar2;
}
