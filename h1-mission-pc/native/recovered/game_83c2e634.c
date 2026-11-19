#include "recovered.h"

int * game_83c2e634(int *param_1,uchar param_2,short param_3)

{
  _Alignas(16) byte native_locals[24];
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;



  uVar5 = (uint)param_3;
  (*(int *)(native_locals+0)) = 0;
  (*(undefined4 *)(native_locals+4)) = 0;
  switch(param_2) {
  case '\0':
    FIELD2((*(undefined4 *)(native_locals+4)),0) = -FIELD2(DAT_83c79af4,2);
    (*(int *)(native_locals+0)) = 0x20000;
    if ((uVar5 & 1) == 0) {
      sVar1 = 1 - FIELD2(DAT_83c79af4,2);
    }
    else {
      sVar1 = (ushort)(*(undefined4 *)(native_locals+4)) - 1;
    }
    break;
  case '\x01':
    uVar4 = 1;
    goto LAB_83c2e6e0;
  case '\x02':
    (*(int *)(native_locals+0)) = 0xffff;
    if ((uVar5 & 1) == 0) {
      uVar3 = 1 - FIELD2(DAT_83c79af4,2);
      uVar4 = FIELD2(DAT_83c79af4,2) + 1;
    }
    else {
LAB_83c2e73c:
      uVar3 = -FIELD2(DAT_83c79af4,2);
      uVar4 = FIELD2(DAT_83c79af4,2);
    }
    goto LAB_83c2e730;
  case '\x03':
    uVar4 = 0xffff;
LAB_83c2e6e0:
    (*(int *)(native_locals+0)) = (uint)uVar4 << 0x10;
    if ((uVar5 + (int)(short)uVar4 & 1) == 0) {
      uVar2 = 0xffff;
LAB_83c2e700:
      (*(int *)(native_locals+0)) = CONCAT22(FIELD2((*(int *)(native_locals+0)),2),uVar2);
    }
    goto switchD_83c2e66c_default;
  case '\x04':
    (*(int *)(native_locals+0)) = -0x20000;
    FIELD2((*(undefined4 *)(native_locals+4)),0) = FIELD2(DAT_83c79af4,2);
    sVar1 = FIELD2(DAT_83c79af4,2) + 1;
    if ((uVar5 & 1) != 0) {
      sVar1 = FIELD2(DAT_83c79af4,2) - 1;
    }
    break;
  case '\x05':
    uVar4 = 0xffff;
    goto LAB_83c2e78c;
  case '\x06':
    (*(int *)(native_locals+0)) = 1;
    if ((uVar5 & 1) == 0) goto LAB_83c2e73c;
    uVar3 = ~FIELD2(DAT_83c79af4,2);
    uVar4 = FIELD2(DAT_83c79af4,2) - 1;
LAB_83c2e730:
    (*(undefined4 *)(native_locals+4)) = CONCAT22(uVar4,uVar3);
    goto switchD_83c2e66c_default;
  case '\a':
    uVar4 = 1;
LAB_83c2e78c:
    (*(int *)(native_locals+0)) = (uint)uVar4 << 0x10;
    if ((uVar5 + (int)(short)uVar4 & 1) == 0) goto switchD_83c2e66c_default;
    uVar2 = 1;
    goto LAB_83c2e700;
  default:
    goto switchD_83c2e66c_default;
  }
  (*(undefined4 *)(native_locals+4)) = CONCAT22(sVar1,(ushort)(*(undefined4 *)(native_locals+4)));
switchD_83c2e66c_default:
  *param_1 = (*(int *)(native_locals+0));
  param_1[1] = (*(undefined4 *)(native_locals+4));
  return param_1;
}
