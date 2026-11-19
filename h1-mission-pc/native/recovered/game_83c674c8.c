#include "recovered.h"

int game_83c674c8(uint param_1,uint param_2,int *param_3,int param_4,uchar *param_5)

{
  uint uVar1;
  uint uVar2;
  uchar uVar3;
  uint uVar4;
  uchar *puVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  ulonglong uVar9;
  ulonglong uVar10;

  uVar10 = CONCAT44(param_2,param_1);
  uVar4 = game_83c69410(param_1,param_2,0,0);
  uVar2 = DAT_83c79204;
  uVar1 = DAT_83c79200;
  if (uVar4 == 0) {
    *param_5 = '0';
    return 1;
  }
  if (param_4 == 0) {
    return 0;
  }
  iVar8 = 0;
  if (0 < param_4 + 1) {
    do {
      uVar7 = (uint)(uVar10 >> 0x20);
      uVar4 = game_83c697d0((uint)uVar10,uVar7);
      param_5[iVar8] = (char)uVar4 + '0';
      uVar9 = game_83c696e0(uVar4);
      uVar10 = game_83c68d48((uint)uVar10,uVar7,(uint)uVar9,(uint)(uVar9 >> 0x20));
      uVar10 = game_83c68dc0((uint)uVar10,(uint)(uVar10 >> 0x20),uVar1,uVar2);
      iVar8 = iVar8 + 1;
    } while (iVar8 < param_4 + 1);
  }
  iVar8 = iVar8 + -1;
  if ((param_4 - *param_3) + -1 < 0x10) {
    puVar5 = param_5 + iVar8;
    if ((0xf < *param_3 + 1) || (puVar5 = param_5 + iVar8, iVar8 < 0x10)) goto LAB_83c675e8;
    iVar8 = 0xf;
  }
  puVar5 = param_5 + iVar8;
LAB_83c675e8:
  if ((char)*puVar5 < '5') {
    param_5[iVar8] = '0';
    do {
      iVar6 = iVar8;
      iVar8 = iVar6 + -1;
    } while (param_5[iVar6 + -1] == '0');
  }
  else {
    do {
      iVar6 = iVar8;
      if (iVar6 == 0) {
        *param_5 = '1';
        *param_3 = *param_3 + 1;
        return 1;
      }
      param_5[iVar6] = '0';
      uVar3 = param_5[iVar6 + -1] + '\x01';
      param_5[iVar6 + -1] = uVar3;
      iVar8 = iVar6 + -1;
    } while ('9' < (char)uVar3);
  }
  return iVar6;
}
