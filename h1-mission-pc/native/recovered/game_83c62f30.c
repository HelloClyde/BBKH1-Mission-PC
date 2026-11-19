#include "recovered.h"

ulonglong game_83c62f30(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  ulonglong uVar5;

  uVar3 = (int)param_2 >> 0x14 & 0x7ff;
  uVar2 = uVar3 - 0x3ff;
  iVar1 = (int)param_2 >> 0x1f;
  if ((int)uVar2 < 0x14) {
    if ((int)uVar2 < 0) {
      if ((param_2 & 0x7fffffff) == 0 && param_1 == 0) {
        return CONCAT44(param_2,param_1);
      }
      uVar3 = param_1 | param_2 & 0xfffff;
      uVar2 = *(uint *)(&DAT_83c78870 + iVar1 * -8);
      uVar4 = *(uint *)(&DAT_83c78874 + iVar1 * -8);
      uVar5 = game_83c68ce0(uVar2,uVar4,param_1,
                           param_2 & 0xfffe0000 | (uVar3 | -uVar3) >> 0xc & 0x80000);
      uVar5 = game_83c68d48((uint)uVar5,(uint)(uVar5 >> 0x20),uVar2,uVar4);
      return CONCAT44((uint)(uVar5 >> 0x20) & 0x7fffffff | iVar1 * -0x80000000,(int)uVar5);
    }
    uVar3 = 0xfffff >> (uVar2 & 0x1f);
    if ((param_2 & uVar3) == 0 && param_1 == 0) {
      return CONCAT44(param_2,param_1);
    }
    uVar3 = uVar3 >> 1;
    if ((param_2 & uVar3) != 0 || param_1 != 0) {
      if (uVar2 == 0x13) {
        param_1 = 0x40000000;
      }
      else {
        param_2 = param_2 & ~uVar3 | 0x20000 >> (uVar2 & 0x1f);
      }
    }
  }
  else {
    uVar3 = uVar3 - 0x413;
    if (0x33 < (int)uVar2) {
      if (uVar2 != 0x400) {
        return CONCAT44(param_2,param_1);
      }
      uVar5 = game_83c68ce0(param_1,param_2,param_1,param_2);
      return uVar5;
    }
    uVar2 = 0xffffffff >> (uVar3 & 0x1f);
    if ((param_1 & uVar2) == 0) {
      return CONCAT44(param_2,param_1);
    }
    uVar2 = uVar2 >> 1;
    if ((param_1 & uVar2) != 0) {
      param_1 = param_1 & ~uVar2 | 0x40000000 >> (uVar3 & 0x1f);
    }
  }
  uVar3 = *(uint *)(&DAT_83c78870 + iVar1 * -8);
  uVar2 = *(uint *)(&DAT_83c78874 + iVar1 * -8);
  uVar5 = game_83c68ce0(uVar3,uVar2,param_1,param_2);
  uVar5 = game_83c68d48((uint)uVar5,(uint)(uVar5 >> 0x20),uVar3,uVar2);
  return uVar5;
}
