#include "recovered.h"

uint game_83c11024(short param_1,short param_2,short param_3,short param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;

  iVar2 = (int)param_1;
  iVar4 = (int)param_3;
  uVar3 = (uint)param_2;
  uVar5 = (uint)param_4;
  if (((((iVar2 != iVar4) || (uVar7 = 4, uVar5 != uVar3 - 2)) &&
       ((iVar6 = iVar2 - iVar4, iVar6 != 1 || (uVar7 = 2, uVar3 != uVar5)))) &&
      ((iVar1 = iVar4 - iVar2, iVar1 != 1 || (uVar7 = 6, uVar3 != uVar5)))) &&
     ((iVar2 != iVar4 || (uVar7 = 0, uVar3 != uVar5 - 2)))) {
    if ((uVar3 & 1) == 0) {
      if ((iVar2 == iVar4) && (uVar5 == uVar3 - 1)) {
        return 3;
      }
      if ((iVar1 == 1) && (uVar3 - uVar5 == 1)) {
        return 5;
      }
      if ((iVar2 == iVar4) && (uVar3 == uVar5 - 1)) {
        return 1;
      }
      if (iVar1 != 1) {
        return 0xff;
      }
      if (uVar5 - uVar3 == 1) {
        return 7;
      }
    }
    else {
      if ((iVar6 == 1) && (uVar3 - uVar5 == 1)) {
        return 3;
      }
      if ((iVar2 == iVar4) && (uVar5 == uVar3 - 1)) {
        return 5;
      }
      if ((iVar6 == 1) && (uVar5 - uVar3 == 1)) {
        return 1;
      }
      if ((iVar2 == iVar4) && (uVar3 == uVar5 - 1)) {
        return 7;
      }
    }
    uVar7 = 0xff;
  }
  return uVar7;
}
