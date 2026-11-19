#include "recovered.h"

uint game_83c67d68(int param_1,int param_2)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int unaff_gp;

  uVar2 = param_1 + 3U & 0xfffffffc;
  *(uint *)(unaff_gp + 0x140) = uVar2;
  uVar3 = param_2 + 3U & 0xfffffffc;
  *(uint *)(unaff_gp + 0x13c) = uVar3;
  bVar1 = uVar3 < uVar2 + 0x10;
  if (!bVar1) {
    *(undefined4 *)(unaff_gp + 0x14c) = *(undefined4 *)(unaff_gp + 0x140);
    *(int *)(unaff_gp + 0x144) = *(int *)(unaff_gp + 0x13c) + -8;
    *(undefined4 *)(unaff_gp + 0x148) = 0;
  }
  return (uint)bVar1;
}
