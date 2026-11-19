#include "recovered.h"

char * game_83c668bc(int *param_1,char *param_2,char *param_3)

{
  char cVar1;
  undefined4 *puVar2;
  short *psVar3;
  uint *puVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  uint uVar9;
  uint uVar10;

  param_1[9] = 0;
  param_1[0xe] = 0;
  param_1[10] = 0;
  param_1[0xf] = 0;
  param_1[0xb] = 0;
  param_1[0x10] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  switch(*param_2) {
  case '%':
    cVar1 = '%';
    goto LAB_83c66b98;
  default:
    *param_3 = *param_2;
    param_1[0xe] = 1;
    param_1[6] = 0;
    break;
  case 'E':
  case 'G':
  case 'e':
  case 'f':
  case 'g':
    piVar5 = (int *)*param_1;
    *param_1 = (int)(piVar5 + 2);
    iVar6 = *piVar5;
    uVar9 = piVar5[1];
    if ((int)uVar9 < 0) {
      *param_3 = '-';
      param_1[0xe] = 1;
      uVar9 = uVar9 & 0x7fffffff;
    }
    else {
      if (param_1[2] == 0x20) {
        *param_3 = ' ';
      }
      else {
        if (param_1[2] != 0x2b) goto LAB_83c66b38;
        *param_3 = '+';
      }
      param_1[0xe] = 1;
    }
LAB_83c66b38:
    param_1[8] = (int)(param_3 + param_1[0xe]);
    if (*param_2 == 'G') {
      *param_2 = 'E';
    }
    else if (*param_2 == 'g') {
      *param_2 = 'e';
    }
    if (param_1[7] < 0) {
      param_1[7] = 6;
    }
    game_83c66d74((int)param_1,(uint)param_2,iVar6,uVar9,param_2);
    iVar6 = param_1[6];
    goto LAB_83c66bc8;
  case 'X':
  case 'o':
  case 'u':
  case 'x':
    if (param_1[5] == 0x68) {
      psVar3 = (short *)*param_1;
      *param_1 = (int)(psVar3 + 2);
      uVar9 = (uint)*psVar3;
    }
    else {
      puVar4 = (uint *)*param_1;
      *param_1 = (int)(puVar4 + 1);
      uVar9 = *puVar4;
    }
    if ((param_1[4] == 0x48) && (*param_2 != 'u')) {
      param_3[param_1[0xe]] = '0';
      iVar6 = param_1[0xe];
      param_1[0xe] = iVar6 + 1;
      if (*param_2 != 'o') {
        param_3[iVar6 + 1] = *param_2;
        param_1[0xe] = param_1[0xe] + 1;
      }
    }
    param_1[8] = (int)(param_3 + param_1[0xe]);
    uVar10 = 8;
    if ((*param_2 != 'o') && (uVar10 = 10, *param_2 != 'u')) {
      uVar10 = 0x10;
    }
    goto LAB_83c66ac0;
  case 'c':
    pcVar8 = (char *)*param_1;
    *param_1 = (int)(pcVar8 + 4);
    cVar1 = *pcVar8;
LAB_83c66b98:
    *param_3 = cVar1;
    param_1[8] = (int)(param_3 + 1);
    param_1[0xe] = 1;
    break;
  case 'd':
  case 'i':
    if (param_1[5] == 0x68) {
      psVar3 = (short *)*param_1;
      *param_1 = (int)(psVar3 + 2);
      uVar9 = (uint)*psVar3;
    }
    else {
      puVar4 = (uint *)*param_1;
      *param_1 = (int)(puVar4 + 1);
      uVar9 = *puVar4;
    }
    if ((int)uVar9 < 0) {
      *param_3 = '-';
      param_1[0xe] = 1;
      uVar9 = -uVar9;
    }
    else {
      if (param_1[2] == 0x20) {
        *param_3 = ' ';
      }
      else {
        if (param_1[2] != 0x2b) goto LAB_83c669ec;
        *param_3 = '+';
      }
      param_1[0xe] = 1;
    }
LAB_83c669ec:
    param_1[8] = (int)(param_3 + param_1[0xe]);
    uVar10 = 10;
LAB_83c66ac0:
    game_83c66c38((int)param_1,uVar9,uVar10,param_2);
    iVar6 = param_1[6];
    goto LAB_83c66bc8;
  case 's':
    puVar2 = (undefined4 *)*param_1;
    *param_1 = (int)(puVar2 + 1);
    pcVar8 = (char *)*puVar2;
    param_1[8] = (int)pcVar8;
    iVar6 = game_83c50d94(pcVar8);
    param_1[0xf] = iVar6;
    iVar7 = param_1[7];
    if ((-1 < iVar7) && (iVar7 < iVar6)) {
      param_1[0xf] = iVar7;
    }
  }
  iVar6 = param_1[6];
LAB_83c66bc8:
  iVar6 = (((((iVar6 - param_1[0xe]) - param_1[10]) - param_1[0xf]) - param_1[0xb]) - param_1[0x10])
          - param_1[0xc];
  param_1[6] = iVar6;
  if (0 < iVar6) {
    if (param_1[1] == 0x4c) {
      param_1[9] = iVar6;
    }
    else {
      param_1[0xd] = param_1[6];
    }
  }
  return param_2 + 1;
}
