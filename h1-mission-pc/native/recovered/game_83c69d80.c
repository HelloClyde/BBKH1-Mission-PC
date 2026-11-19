#include "recovered.h"

ulonglong game_83c69d80(uint *param_1)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;

  uVar4 = *param_1;
  uVar6 = param_1[4];
  uVar7 = param_1[5];
  uVar8 = 0;
  if (uVar4 < 2) {
    uVar7 = uVar7 | 0x80000;
    uVar8 = 0x7ff;
    goto LAB_83c69db4;
  }
  if (uVar4 == 4) {
LAB_83c69f88:
    uVar8 = 0x7ff;
  }
  else if (uVar4 != 2) {
    if (uVar6 == 0 && uVar7 == 0) goto LAB_83c69db4;
    uVar4 = param_1[2];
    if ((int)uVar4 < -0x3fe) {
      uVar4 = -uVar4 - 0x3fe;
      if ((int)uVar4 < 0x39) {
        if ((int)(uVar4 * 0x4000000) < 0) {
          uVar2 = 1 << (uVar4 & 0x1f);
          iVar3 = 0;
        }
        else {
          uVar2 = 0 << (uVar4 & 0x1f);
          if (uVar4 * 0x4000000 != 0) {
            uVar2 = uVar2 | 1U >> (-uVar4 & 0x1f);
          }
          iVar3 = 1 << (uVar4 & 0x1f);
        }
        uVar2 = uVar7 & (uVar2 - 1) + (uint)(iVar3 - 1U != 0xffffffff);
        if ((int)(uVar4 * 0x4000000) < 0) {
          uVar5 = uVar7 >> (uVar4 & 0x1f);
          uVar7 = 0;
        }
        else {
          uVar5 = uVar6 >> (uVar4 & 0x1f);
          if (uVar4 * 0x4000000 != 0) {
            uVar5 = uVar5 | uVar7 << (-uVar4 & 0x1f);
          }
          uVar7 = uVar7 >> (uVar4 & 0x1f);
        }
        uVar6 = uVar5 | ((uVar6 & iVar3 - 1U) != 0 || uVar2 != 0);
      }
      else {
        uVar6 = 0;
        uVar7 = 0;
      }
      if ((uVar6 & 0xff) == 0x80) {
        if ((uVar6 & 0x100) != 0) {
          uVar6 = uVar6 + 0x80;
          bVar1 = uVar6 < 0x80;
          goto LAB_83c69e80;
        }
      }
      else {
        uVar6 = uVar6 + 0x7f;
        bVar1 = uVar6 < 0x7f;
LAB_83c69e80:
        uVar7 = uVar7 + bVar1;
      }
      uVar2 = uVar7 << 0x18;
      if (0xfffffff < uVar7) {
        uVar8 = 1;
LAB_83c69e9c:
        uVar2 = uVar7 << 0x18;
      }
    }
    else {
      if (0x3ff < (int)uVar4) goto LAB_83c69f88;
      uVar8 = uVar4 + 0x3ff;
      if ((uVar6 & 0xff) == 0x80) {
        if ((uVar6 & 0x100) != 0) {
          uVar6 = uVar6 + 0x80;
          bVar1 = uVar6 < 0x80;
          goto LAB_83c69fbc;
        }
      }
      else {
        uVar6 = uVar6 + 0x7f;
        bVar1 = uVar6 < 0x7f;
LAB_83c69fbc:
        uVar7 = uVar7 + bVar1;
      }
      uVar2 = uVar7 << 0x18;
      if (0x1fffffff < uVar7) {
        uVar6 = uVar6 >> 1 | uVar7 << 0x1f;
        uVar7 = uVar7 >> 1;
        uVar8 = uVar4 + 0x400;
        goto LAB_83c69e9c;
      }
    }
    uVar6 = uVar6 >> 8 | uVar2;
    uVar7 = uVar7 >> 8;
    goto LAB_83c69db4;
  }
  uVar6 = 0;
  uVar7 = 0;
LAB_83c69db4:
  return CONCAT44(uVar7 & 0xfffff | (uVar8 & 0x7ff) << 0x14 | param_1[1] << 0x1f,uVar6);
}
