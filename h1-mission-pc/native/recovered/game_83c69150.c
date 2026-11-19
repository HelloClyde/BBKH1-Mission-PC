#include "recovered.h"

ulonglong game_83c69150(uint param_1,uint param_2,uint param_3,uint param_4)

{
  _Alignas(16) byte native_locals[88];
  bool bVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  ulonglong uVar7;















  (*(uint *)(native_locals+48)) = param_1;
  (*(uint *)(native_locals+52)) = param_2;
  (*(uint *)(native_locals+56)) = param_3;
  (*(uint *)(native_locals+60)) = param_4;
  game_83c6a020(&(*(uint *)(native_locals+48)),&(*(uint *)(native_locals+0)));
  game_83c6a020(&(*(uint *)(native_locals+56)),&(*(uint *)(native_locals+24)));
  puVar2 = &(*(uint *)(native_locals+0));
  uVar3 = (*(uint *)(native_locals+16));
  uVar6 = (*(uint *)(native_locals+20));
  if (((*(uint *)(native_locals+0)) < 2) || (puVar2 = &(*(uint *)(native_locals+24)), (*(uint *)(native_locals+24)) < 2)) goto LAB_83c691f0;
  (*(uint *)(native_locals+4)) = (*(uint *)(native_locals+4)) ^ (*(uint *)(native_locals+28));
  if (((*(uint *)(native_locals+0)) == 4) || ((*(uint *)(native_locals+0)) == 2)) {
    puVar2 = (uint *)&DAT_83c79040;
    if ((*(uint *)(native_locals+0)) != (*(uint *)(native_locals+24))) {
      puVar2 = &(*(uint *)(native_locals+0));
    }
    goto LAB_83c691f0;
  }
  if ((*(uint *)(native_locals+24)) == 4) {
    (*(uint *)(native_locals+16)) = 0;
    (*(uint *)(native_locals+20)) = 0;
    (*(int *)(native_locals+8)) = 0;
    puVar2 = &(*(uint *)(native_locals+0));
    uVar3 = (*(uint *)(native_locals+16));
    uVar6 = (*(uint *)(native_locals+20));
    goto LAB_83c691f0;
  }
  if ((*(uint *)(native_locals+24)) == 2) {
    (*(uint *)(native_locals+0)) = 4;
    puVar2 = &(*(uint *)(native_locals+0));
    goto LAB_83c691f0;
  }
  (*(int *)(native_locals+8)) = (*(int *)(native_locals+8)) - (*(int *)(native_locals+32));
  if ((*(uint *)(native_locals+20)) < (*(uint *)(native_locals+44))) {
LAB_83c69358:
    (*(int *)(native_locals+8)) = (*(int *)(native_locals+8)) + -1;
    (*(uint *)(native_locals+20)) = (*(uint *)(native_locals+20)) << 1 | (*(uint *)(native_locals+16)) >> 0x1f;
    (*(uint *)(native_locals+16)) = (*(uint *)(native_locals+16)) << 1;
    bVar1 = (*(uint *)(native_locals+20)) < (*(uint *)(native_locals+44));
  }
  else {
    bVar1 = false;
    if (((*(uint *)(native_locals+44)) == (*(uint *)(native_locals+20))) && ((*(uint *)(native_locals+16)) < (*(uint *)(native_locals+40)))) goto LAB_83c69358;
  }
  uVar4 = 0x10000000;
  uVar3 = 0;
  uVar5 = 0;
  uVar6 = 0;
  do {
    if ((!bVar1) && (((*(uint *)(native_locals+44)) != (*(uint *)(native_locals+20)) || ((*(uint *)(native_locals+40)) <= (*(uint *)(native_locals+16)))))) {
      bVar1 = (*(uint *)(native_locals+16)) < (*(uint *)(native_locals+40));
      (*(uint *)(native_locals+16)) = (*(uint *)(native_locals+16)) - (*(uint *)(native_locals+40));
      (*(uint *)(native_locals+20)) = ((*(uint *)(native_locals+20)) - (*(uint *)(native_locals+44))) - (uint)bVar1;
      uVar5 = uVar5 | uVar3;
      uVar6 = uVar6 | uVar4;
    }
    uVar3 = uVar3 >> 1 | uVar4 << 0x1f;
    uVar4 = uVar4 >> 1;
    (*(uint *)(native_locals+20)) = (*(uint *)(native_locals+20)) << 1 | (*(uint *)(native_locals+16)) >> 0x1f;
    (*(uint *)(native_locals+16)) = (*(uint *)(native_locals+16)) << 1;
    bVar1 = (*(uint *)(native_locals+20)) < (*(uint *)(native_locals+44));
  } while (uVar3 != 0 || uVar4 != 0);
  puVar2 = &(*(uint *)(native_locals+0));
  uVar3 = uVar5;
  if (((uVar5 & 0xff) == 0x80) && (((uVar5 & 0x100) != 0 || ((*(uint *)(native_locals+16)) != 0 || (*(uint *)(native_locals+20)) != 0)))) {
    uVar3 = uVar5 + 0x80;
    uVar6 = uVar6 + (uVar5 + 0x80 < 0x80);
  }
LAB_83c691f0:
  (*(uint *)(native_locals+20)) = uVar6;
  (*(uint *)(native_locals+16)) = uVar3;
  uVar7 = game_83c69d80(puVar2);
  return uVar7;
}
