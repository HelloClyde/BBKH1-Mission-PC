#include "recovered.h"

uint game_83c28584(uint param_1,uint param_2,uint param_3,uint param_4,short param_5,short param_6,
                 short param_7,short param_8)

{
  uchar uVar1;
  int iVar2;
  int iVar3;
  undefined3 extraout_var;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;

  uVar5 = param_3 & 0xff;
  iVar2 = game_83c67de0((int)param_7 - (int)param_5);
  iVar3 = game_83c67de0((int)param_8 - (int)param_6);
  uVar4 = 0;
  if ((int)(short)iVar2 * (int)(short)iVar2 + (int)(short)iVar3 * (int)(short)iVar3 <=
      (int)((param_4 & 0xff) * (param_4 & 0xff) * 0x10)) {
    if (0x48 < uVar5) {
      uVar5 = 0x48;
    }
    if (uVar5 == 0) {
      uVar5 = 2;
    }
    uVar7 = 0x48 / uVar5;
    if (uVar5 == 0) {
      trap(7);
    }
    uVar6 = param_2 & 0xff;
    if (uVar7 < (param_2 & 0xff)) {
      uVar6 = uVar7;
    }
    uVar4 = 1;
    if (uVar6 < uVar7) {
      uVar4 = uVar6 * uVar5 & 0xff;
      if (uVar4 < 2) {
        uVar4 = 0x12;
      }
      iVar2 = (int)(uVar4 - 1) >> 1;
      uVar7 = (int)((param_1 & 0xff) + iVar2) % 0x48 & 0xff;
      uVar4 = (int)(((param_1 & 0xff) - iVar2) + 0x48) % 0x48 & 0xff;
      uVar1 = game_83c28770(param_5,param_6,param_7,param_8);
      uVar5 = CONCAT31(extraout_var,uVar1);
      if (uVar7 < uVar4) {
        if ((uVar5 >= uVar4) && (uVar5 < 0x49)) {
          return 1;
        }
      }
      else if (uVar5 < uVar4) {
        return 0;
      }
      uVar4 = 1;
      if (uVar7 < uVar5) {
        uVar4 = 0;
      }
    }
  }
  return uVar4;
}
