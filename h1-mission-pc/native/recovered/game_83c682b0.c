#include "recovered.h"

uint game_83c682b0(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[80];
  ulonglong uVar1;
  uint uVar2;
  uint *puVar3;















  (*(uint *)(native_locals+48)) = param_1;
  (*(uint *)(native_locals+52)) = param_2;
  game_83c69b30(&(*(uint *)(native_locals+48)),&(*(uint *)(native_locals+0)));
  game_83c69b30(&(*(uint *)(native_locals+52)),&(*(uint *)(native_locals+16)));
  puVar3 = &(*(uint *)(native_locals+32));
  if ((*(uint *)(native_locals+0)) < 2) {
LAB_83c6832c:
    (*(uint *)(native_locals+4)) = (uint)((*(uint *)(native_locals+4)) != (*(uint *)(native_locals+20)));
    puVar3 = &(*(uint *)(native_locals+0));
  }
  else {
    if (1 < (*(uint *)(native_locals+16))) {
      if ((*(uint *)(native_locals+0)) == 4) {
        puVar3 = (uint *)&DAT_83c79030;
        if ((*(uint *)(native_locals+16)) == 2) goto LAB_83c68344;
        goto LAB_83c6832c;
      }
      if ((*(uint *)(native_locals+16)) == 4) {
        puVar3 = (uint *)&DAT_83c79030;
        if (((*(uint *)(native_locals+0)) ^ 2) == 0) goto LAB_83c68344;
      }
      else {
        if (((*(uint *)(native_locals+0)) ^ 2) == 0) goto LAB_83c6832c;
        if ((*(uint *)(native_locals+16)) != 2) {
          uVar1 = (ulonglong)(*(uint *)(native_locals+12)) * (ulonglong)(*(uint *)(native_locals+28));
          (*(int *)(native_locals+40)) = (*(int *)(native_locals+8)) + (*(int *)(native_locals+24)) + 2;
          (*(uint *)(native_locals+36)) = (uint)((*(uint *)(native_locals+4)) != (*(uint *)(native_locals+20)));
          if ((longlong)uVar1 < 0) {
            uVar2 = (uint)uVar1;
            (*(int *)(native_locals+40)) = (*(int *)(native_locals+8)) + (*(int *)(native_locals+24)) + 3;
            if ((uVar1 & 0x100000000) != 0) {
              uVar2 = uVar2 >> 1 | 0x80000000;
            }
            uVar1 = CONCAT44((uint)(uVar1 >> 0x21),uVar2);
          }
          if (uVar1 < 0x4000000000000000) {
            do {
              uVar2 = (int)(uVar1 >> 0x20) << 1;
              (*(int *)(native_locals+40)) = (*(int *)(native_locals+40)) + -1;
              if ((int)uVar1 < 0) {
                uVar2 = uVar2 | 1;
              }
              uVar1 = CONCAT44(uVar2,(int)uVar1 << 1);
            } while (uVar2 < 0x40000000);
          }
          (*(uint *)(native_locals+44)) = (uint)(uVar1 >> 0x20);
          if ((((*(uint *)(native_locals+44)) & 0x7f) == 0x40) && (((uVar1 & 0x8000000000) != 0 || ((int)uVar1 != 0)))) {
            (*(uint *)(native_locals+44)) = (*(uint *)(native_locals+44)) + 0x40;
          }
          (*(uint *)(native_locals+32)) = 3;
          goto LAB_83c68344;
        }
      }
    }
    (*(uint *)(native_locals+20)) = (uint)((*(uint *)(native_locals+4)) != (*(uint *)(native_locals+20)));
    puVar3 = &(*(uint *)(native_locals+16));
  }
LAB_83c68344:
  uVar2 = game_83c699c0(puVar3);
  return uVar2;
}
