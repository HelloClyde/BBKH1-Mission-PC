#include "recovered.h"

char game_83c12e04(short param_1,uint param_2,short param_3,uint param_4,int param_5,char param_6)

{
  char cVar1;
  uint uVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  char cVar8;
  int iVar9;
  int unaff_s6;
  int unaff_s7;

  iVar9 = (int)param_1;
  cVar8 = '\0';
  uVar7 = 0;
  cVar1 = '\0';
  if (param_5 != 0) {
    iVar4 = iVar9;
    if (param_6 == '\0') {
      unaff_s7 = 0xc;
      unaff_s6 = 6;
    }
    else if (param_6 == '\x03') {
      unaff_s7 = 0x10;
      unaff_s6 = 8;
    }
    while( true ) {
      uVar2 = game_83c50d94((char *)param_5);
      iVar5 = iVar4 + unaff_s7;
      iVar4 = iVar4 + unaff_s6;
      uVar6 = uVar7 + 2;
      if (uVar2 < uVar7) break;
      if (*(char *)(param_5 + uVar7) < '\0') {
        if (param_3 < iVar5) {
          iVar5 = iVar9 + unaff_s7;
          cVar8 = cVar8 + '\x01';
        }
        sVar3 = (short)iVar5;
      }
      else {
        if (param_3 < iVar4) {
          iVar4 = iVar9 + unaff_s6;
          cVar8 = cVar8 + '\x01';
        }
        sVar3 = (short)iVar4;
        uVar6 = uVar7 + 1;
      }
      uVar7 = uVar6 & 0xffff;
      iVar4 = (int)sVar3;
    }
    cVar1 = cVar8 + '\x01';
  }
  return cVar1;
}
