#include "recovered.h"

uint game_83c2292c(uint param_1,uint param_2,int param_3)

{
  ushort uVar1;
  ushort uVar2;
  int in_v0;
  short *psVar3;
  int in_v1;
  short *psVar4;
  uint uVar5;
  int iVar6;
  short *psVar7;
  short *psVar8;
  int iVar9;

  psVar4 = (short *)(in_v1 * 4 + param_3);
  psVar3 = (short *)(in_v0 * 4 + param_3);
  psVar7 = *(short **)(psVar3 + 6);
  psVar8 = *(short **)(psVar4 + 6);
  iVar6 = ((*psVar3 * 0x20 + ((ushort)psVar3[1] & 1) * -0x10) - (int)*psVar7) -
          ((*psVar4 * 0x20 + ((ushort)psVar4[1] & 1) * -0x10) - (int)*psVar8);
  iVar9 = (((int)((uint)(ushort)psVar3[1] << 0x10) >> 0xd) - (int)psVar7[1]) -
          (((int)((uint)(ushort)psVar4[1] << 0x10) >> 0xd) - (int)psVar8[1]);
  uVar1 = psVar8[3];
  uVar2 = psVar7[2];
  if ((iVar6 != 0) || (uVar5 = 1, iVar9 != 0)) {
    if (-1 < iVar6) {
      uVar2 = psVar8[2];
    }
    if (iVar9 < 0) {
      uVar1 = psVar7[3];
    }
    iVar6 = game_83c67de0(iVar6);
    uVar5 = 0;
    if (iVar6 < (int)(uint)uVar2) {
      iVar6 = game_83c67de0(iVar9);
      uVar5 = 1;
      if ((int)(uint)uVar1 <= iVar6) {
        uVar5 = 0;
      }
    }
  }
  return uVar5;
}
