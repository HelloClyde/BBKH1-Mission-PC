#include "recovered.h"

uint game_83c325c0(short param_1,short param_2,int param_3,uchar param_4)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  short unaff_s1;
  short unaff_s2;

  uVar5 = game_83c327b0(param_1,param_2);
  if (uVar5 == 0) {
    return 0;
  }
  switch(param_4) {
  case '\0':
    break;
  case '\x01':
    unaff_s2 = *(short *)(param_3 + 4);
    unaff_s1 = *(short *)(param_3 + 6) + -0x10;
    break;
  case '\x02':
    unaff_s1 = *(short *)(param_3 + 6);
    unaff_s2 = *(short *)(param_3 + 4) + -0x20;
    break;
  case '\x03':
    unaff_s1 = *(short *)(param_3 + 6);
    unaff_s2 = *(short *)(param_3 + 4) + 0x20;
    break;
  case '\x04':
    unaff_s2 = *(short *)(param_3 + 4);
    unaff_s1 = *(short *)(param_3 + 6) + 0x10;
    break;
  case '\x05':
    sVar3 = *(short *)(param_3 + 6);
    unaff_s2 = *(short *)(param_3 + 4) + -0x10;
    goto LAB_83c32764;
  case '\x06':
    sVar3 = *(short *)(param_3 + 6);
    unaff_s2 = *(short *)(param_3 + 4) + 0x10;
LAB_83c32764:
    unaff_s1 = sVar3 + -8;
    break;
  case '\a':
    sVar3 = *(short *)(param_3 + 6);
    unaff_s2 = *(short *)(param_3 + 4) + -0x10;
    goto LAB_83c32798;
  case '\b':
    sVar3 = *(short *)(param_3 + 6);
    unaff_s2 = *(short *)(param_3 + 4) + 0x10;
LAB_83c32798:
    unaff_s1 = sVar3 + 8;
    break;
  default:
    goto switchD_83c3261c_default;
  }
switchD_83c3261c_default:
  uVar6 = game_83c31e10(0,unaff_s2,unaff_s1,-0x7c341840);
  uVar5 = 0xffff;
  if ((uVar6 == 0xffff) && (uVar5 = game_83c31e10(0,unaff_s2,unaff_s1,-0x7c322fc0), uVar5 != 0xffff))
  {
    if (param_4 < 5) {
      uVar4 = *(short *)(param_3 + 8) + 4;
    }
    else {
      uVar4 = *(short *)(param_3 + 8) + 3;
    }
    iVar7 = uVar5 * 0x14;
    uVar5 = 0;
    if ((int)(uint)uVar4 < (int)*(short *)(&DAT_83cdd048 + iVar7)) {
      uVar1 = *(undefined2 *)(param_3 + 6);
      uVar2 = *(undefined2 *)(param_3 + 4);
      uVar5 = (uint)uVar4 + (uint)*(ushort *)(&DAT_83cdd04a + iVar7);
      *(short *)(&DAT_83cdd04c + iVar7) = (short)uVar5;
      *(undefined2 *)(&DAT_83cdd050 + iVar7) = uVar2;
      *(undefined2 *)(&DAT_83cdd052 + iVar7) = uVar1;
      *(ushort *)(&DAT_83cdd048 + iVar7) = uVar4;
    }
  }
  return uVar5;
}
