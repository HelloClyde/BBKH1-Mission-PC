#include "recovered.h"

uint game_83c32844(short param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  uint uVar9;

  iVar1 = param_2 * 0x10000;
  uVar9 = iVar1 >> 0x10;
  uVar2 = game_83c327b0(param_1,(short)((uint)(iVar1 + -0x20000) >> 0x10));
  sVar8 = param_1 + -1;
  sVar6 = (short)((uint)iVar1 >> 0x10);
  uVar3 = game_83c327b0(sVar8,sVar6);
  sVar7 = param_1 + 1;
  uVar4 = game_83c327b0(sVar7,sVar6);
  uVar5 = game_83c327b0(param_1,(short)((uVar9 + 2) * 0x10000 >> 0x10));
  uVar5 = uVar2 | uVar3 | uVar4 | uVar5;
  sVar6 = (short)((uVar9 - 1) * 0x10000 >> 0x10);
  if ((uVar9 & 1) == 0) {
    uVar3 = game_83c327b0(param_1,sVar6);
    uVar4 = game_83c327b0(sVar7,sVar6);
    sVar8 = (short)((uVar9 + 1) * 0x10000 >> 0x10);
    uVar9 = game_83c327b0(param_1,sVar8);
    uVar2 = game_83c327b0(sVar7,sVar8);
    uVar2 = uVar5 | uVar3 | uVar4 | uVar9 | uVar2;
  }
  else {
    uVar3 = game_83c327b0(sVar8,sVar6);
    uVar4 = game_83c327b0(param_1,sVar6);
    sVar7 = (short)((uVar9 + 1) * 0x10000 >> 0x10);
    uVar9 = game_83c327b0(sVar8,sVar7);
    uVar2 = game_83c327b0(param_1,sVar7);
    uVar2 = uVar5 | uVar3 | uVar4 | uVar9 | uVar2;
  }
  return uVar2;
}
