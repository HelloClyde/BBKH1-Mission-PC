#include "recovered.h"

int game_83c50dd0(char *param_1,uint *param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;

  iVar6 = 0;
  iVar7 = 1;
  while (iVar2 = game_83c66020(*param_1), iVar2 != 0) {
    param_1 = param_1 + 1;
  }
  cVar3 = *param_1;
  if (*param_1 == '+') {
    param_1 = param_1 + 1;
    cVar3 = *param_1;
  }
  else if (*param_1 == '-') {
    param_1 = param_1 + 1;
    cVar3 = *param_1;
    iVar7 = -1;
  }
  pcVar4 = param_1;
  if (cVar3 == '0') {
    pcVar4 = param_1 + 1;
    iVar2 = game_83c66050(*pcVar4);
    if (iVar2 != 0x58) {
      if (param_3 == 0) {
        cVar3 = *pcVar4;
        param_3 = 8;
        goto LAB_83c50e4c;
      }
      cVar3 = *pcVar4;
      goto LAB_83c50f08;
    }
    pcVar4 = param_1 + 2;
    cVar3 = *pcVar4;
    param_3 = 0x10;
joined_r0x83c50f18:
    while (cVar3 != 0) {
      iVar2 = game_83c66000(cVar3);
      iVar5 = cVar3 + -0x30;
      if (iVar2 == 0) {
        iVar2 = game_83c66050(cVar3);
        if ((iVar2 < 0x41) || (iVar5 = iVar2 + -0x37, param_3 + 0x37 <= iVar2)) break;
      }
      pcVar4 = pcVar4 + 1;
      if (param_3 == 0) {
        trap(7);
      }
      bVar1 = 0x7fffffff / param_3 + -1 <= iVar6;
      iVar6 = iVar6 * param_3 + iVar5;
      if (bVar1) {
        iVar6 = 0x7fffffff;
        DAT_83c794b0 = 0x22;
      }
      cVar3 = *pcVar4;
    }
  }
  else {
LAB_83c50e4c:
    if (param_3 == 0) {
      param_3 = 10;
    }
    else {
LAB_83c50f08:
      if (10 < param_3) goto joined_r0x83c50f18;
    }
    while (iVar2 = game_83c66000(cVar3), iVar2 != 0) {
      if (param_3 == 0) {
        trap(7);
      }
      if (iVar6 < 0x7fffffff / param_3 + -1) {
        iVar6 = iVar6 * param_3 + (int)*pcVar4 + -0x30;
      }
      else {
        DAT_83c794b0 = 0x22;
        iVar6 = 0x7fffffff;
      }
      pcVar4 = pcVar4 + 1;
      cVar3 = *pcVar4;
    }
  }
  if (param_2 != (uint *)0x0) {
    *param_2 = (uint)pcVar4;
  }
  if (iVar7 == -1) {
    iVar6 = -iVar6;
  }
  return iVar6;
}
