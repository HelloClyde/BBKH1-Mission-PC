#include "recovered.h"

ulonglong game_83c68dc0(uint param_1,uint param_2,uint param_3,uint param_4)

{
  _Alignas(16) byte native_locals[128];
  uint uVar1;
  longlong lVar2;
  longlong lVar3;
  ulonglong uVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  ulonglong uVar11;



















  (*(uint *)(native_locals+72)) = param_1;
  (*(uint *)(native_locals+76)) = param_2;
  (*(uint *)(native_locals+80)) = param_3;
  (*(uint *)(native_locals+84)) = param_4;
  game_83c6a020(&(*(uint *)(native_locals+72)),&(*(uint *)(native_locals+0)));
  game_83c6a020(&(*(uint *)(native_locals+80)),&(*(uint *)(native_locals+24)));
  puVar5 = &(*(uint *)(native_locals+48));
  if ((*(uint *)(native_locals+0)) < 2) {
LAB_83c68e54:
    (*(uint *)(native_locals+4)) = (uint)((*(uint *)(native_locals+4)) != (*(uint *)(native_locals+28)));
    puVar5 = &(*(uint *)(native_locals+0));
  }
  else {
    if (1 < (*(uint *)(native_locals+24))) {
      if ((*(uint *)(native_locals+0)) == 4) {
        puVar5 = (uint *)&DAT_83c79040;
        if ((*(uint *)(native_locals+24)) == 2) goto LAB_83c68e6c;
        goto LAB_83c68e54;
      }
      if ((*(uint *)(native_locals+24)) == 4) {
        puVar5 = (uint *)&DAT_83c79040;
        if (((*(uint *)(native_locals+0)) ^ 2) == 0) goto LAB_83c68e6c;
      }
      else {
        if (((*(uint *)(native_locals+0)) ^ 2) == 0) goto LAB_83c68e54;
        if ((*(uint *)(native_locals+24)) != 2) {
          uVar10 = 0;
          lVar2 = (ulonglong)(*(uint *)(native_locals+44)) * (ulonglong)(*(uint *)(native_locals+16));
          uVar7 = (uint)((ulonglong)lVar2 >> 0x20);
          lVar3 = (ulonglong)(*(uint *)(native_locals+40)) * (ulonglong)(*(uint *)(native_locals+20)) + lVar2;
          uVar8 = (uint)lVar3;
          uVar9 = (uint)((ulonglong)lVar3 >> 0x20);
          uVar6 = (uint)((ulonglong)(*(uint *)(native_locals+40)) * (ulonglong)(*(uint *)(native_locals+16)));
          uVar1 = (uint)((ulonglong)(*(uint *)(native_locals+40)) * (ulonglong)(*(uint *)(native_locals+16)) >> 0x20);
          if ((uVar9 < uVar7) || ((uVar7 == uVar9 && (uVar8 < (uint)lVar2)))) {
            uVar10 = 1;
          }
          uVar8 = uVar1 + uVar8;
          (*(ulonglong *)(native_locals+64)) = (ulonglong)(*(uint *)(native_locals+44)) * (ulonglong)(*(uint *)(native_locals+20)) + CONCAT44(uVar10,uVar9) +
                     (ulonglong)(uVar8 < uVar1);
          (*(uint *)(native_locals+52)) = (uint)((*(uint *)(native_locals+4)) != (*(uint *)(native_locals+28)));
          (*(int *)(native_locals+56)) = (*(int *)(native_locals+8)) + (*(int *)(native_locals+32)) + 4;
          uVar11 = (*(ulonglong *)(native_locals+64));
          if (0x1fffffffffffffff < (*(ulonglong *)(native_locals+64))) {
            do {
              uVar11 = (*(ulonglong *)(native_locals+64)) & 1;
              uVar4 = (*(ulonglong *)(native_locals+64)) >> 0x21;
              (*(int *)(native_locals+56)) = (*(int *)(native_locals+56)) + 1;
              (*(ulonglong *)(native_locals+64)) = (*(ulonglong *)(native_locals+64)) >> 1;
              if (uVar11 != 0) {
                uVar6 = uVar6 >> 1 | uVar8 << 0x1f;
                uVar8 = uVar8 >> 1 | 0x80000000;
              }
              uVar11 = (*(ulonglong *)(native_locals+64));
            } while (0x1fffffff < (uint)uVar4);
          }
          while (uVar11 < 0x1000000000000000) {
            (*(int *)(native_locals+56)) = (*(int *)(native_locals+56)) + -1;
            uVar11 = (*(ulonglong *)(native_locals+64)) << 1;
            uVar7 = (uint)uVar11;
            if ((int)uVar8 < 0) {
              uVar7 = uVar7 | 1;
            }
            (*(ulonglong *)(native_locals+64)) = CONCAT44((int)(uVar11 >> 0x20),uVar7);
            uVar8 = uVar8 << 1 | uVar6 >> 0x1f;
            uVar6 = uVar6 << 1;
          }
          if ((((uint)(*(ulonglong *)(native_locals+64)) & 0xff) == 0x80) &&
             ((((*(ulonglong *)(native_locals+64)) & 0x100) != 0 || (uVar6 != 0 || uVar8 != 0)))) {
            (*(ulonglong *)(native_locals+64)) = (*(ulonglong *)(native_locals+64)) + 0x80;
          }
          (*(uint *)(native_locals+48)) = 3;
          goto LAB_83c68e6c;
        }
      }
    }
    (*(uint *)(native_locals+28)) = (uint)((*(uint *)(native_locals+4)) != (*(uint *)(native_locals+28)));
    puVar5 = &(*(uint *)(native_locals+24));
  }
LAB_83c68e6c:
  uVar11 = game_83c69d80(puVar5);
  return uVar11;
}
