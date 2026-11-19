#include "recovered.h"

uint game_83c66d74(int param_1,uint param_2,int param_3,int param_4,char *param_5)

{
  _Alignas(16) byte native_locals[88];
  char cVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  ulonglong uVar8;
  ulonglong uVar9;



  uVar8 = CONCAT44(param_4,param_3);
  if ((param_4 == 0x7ff00000) && (param_3 == 0)) {
    game_83c510d4(*(uchar **)(param_1 + 0x20),&DAT_83c79028,3);
    *(undefined4 *)(param_1 + 0x3c) = 3;
LAB_83c66e18:
    *(undefined4 *)(param_1 + 0xc) = 0x4c;
    return 0x4c;
  }
  if (0x7fefffff < param_4) {
    game_83c510d4(*(uchar **)(param_1 + 0x20),&DAT_83c7902c,3);
    *(undefined4 *)(param_1 + 0x3c) = 3;
    *(undefined4 *)(param_1 + 0x38) = 0;
    goto LAB_83c66e18;
  }
  (*(uint (*)[2])(native_locals+24))[0] = 0;
  uVar2 = game_83c69530(param_3,param_4,DAT_83c79200,DAT_83c79204);
  if ((int)uVar2 < 0) {
    uVar4 = game_83c694a0(param_3,param_4,0,0);
    uVar9 = CONCAT44(param_4,param_3);
    uVar2 = (*(uint (*)[2])(native_locals+24))[0];
    if (((0 < (int)uVar4) &&
        (uVar4 = game_83c695c0(param_3,param_4,DAT_83c79188,DAT_83c7918c),
        uVar9 = CONCAT44(param_4,param_3), uVar2 = (*(uint (*)[2])(native_locals+24))[0], (int)uVar4 < 0)) &&
       (iVar6 = 0, uVar9 = CONCAT44(param_4,param_3), 0 < DAT_83c79000)) {
      cVar1 = *param_5;
      do {
        uVar4 = (uint)(uVar8 >> 0x20);
        if ((cVar1 == 'e') || (cVar1 == 'E')) {
          uVar9 = game_83c68dc0((uint)uVar8,uVar4,(&DAT_83c78fb0)[iVar6 * 2],
                               (&DAT_83c78fb4)[iVar6 * 2]);
          uVar4 = DAT_83c79200;
          uVar5 = DAT_83c79204;
        }
        else {
          uVar9 = game_83c68dc0((uint)uVar8,uVar4,(&DAT_83c78fb0)[iVar6 * 2],
                               (&DAT_83c78fb4)[iVar6 * 2]);
          uVar4 = DAT_83c79188;
          uVar5 = DAT_83c7918c;
        }
        uVar4 = game_83c695c0((uint)uVar9,(uint)(uVar9 >> 0x20),uVar4,uVar5);
        if ((int)uVar4 < 0) {
          uVar2 = uVar2 - (&DAT_83c79000)[iVar6];
          uVar8 = uVar9;
        }
        iVar6 = iVar6 + 1;
        uVar9 = uVar8;
      } while (0 < (&DAT_83c79000)[iVar6]);
    }
  }
  else {
    iVar6 = 0;
    uVar9 = uVar8;
    uVar2 = (*(uint (*)[2])(native_locals+24))[0];
    if (0 < DAT_83c79000) {
      iVar3 = 0;
      do {
        uVar5 = (uint)(uVar8 >> 0x20);
        uVar4 = game_83c69530((uint)uVar8,uVar5,*(uint *)((int)&DAT_83c78fb0 + iVar3),
                             *(uint *)((int)&DAT_83c78fb4 + iVar3));
        if (-1 < (int)uVar4) {
          uVar8 = game_83c69150((uint)uVar8,uVar5,*(uint *)((int)&DAT_83c78fb0 + iVar3),
                               *(uint *)((int)&DAT_83c78fb4 + iVar3));
          uVar2 = uVar2 + (&DAT_83c79000)[iVar6];
        }
        iVar6 = iVar6 + 1;
        iVar3 = iVar6 * 8;
        uVar9 = uVar8;
      } while (0 < (&DAT_83c79000)[iVar6]);
    }
  }
  (*(uint (*)[2])(native_locals+24))[0] = uVar2;
  uVar4 = (uint)(uVar9 >> 0x20);
  uVar2 = (uint)uVar9;
  if ((*param_5 == 'e') || (*param_5 == 'E')) {
    iVar6 = 0x11;
    if (*(int *)(param_1 + 0x1c) < 0x11) {
      iVar6 = *(int *)(param_1 + 0x1c) + 1;
    }
    iVar6 = game_83c674c8(uVar2,uVar4,(int *)(*(uint (*)[2])(native_locals+24)),iVar6,(*(uchar (*)[24])(native_locals+0)));
    **(uchar **)(param_1 + 0x20) = (*(uchar (*)[24])(native_locals+0))[0];
    iVar3 = 1;
    if (((1 < iVar6) || (*(int *)(param_1 + 0x10) == 0x48)) || (0 < *(int *)(param_1 + 0x1c))) {
      *(undefined1 *)(*(int *)(param_1 + 0x20) + 1) = 0x2e;
      game_83c510d4((uchar *)(*(int *)(param_1 + 0x20) + 2),(*(uchar (*)[24])(native_locals+0)) + 1,iVar6 + -1);
      iVar3 = iVar6 + 1;
    }
    *(int *)(param_1 + 0x3c) = iVar3;
    if (iVar6 + -1 < *(int *)(param_1 + 0x1c)) {
      *(int *)(param_1 + 0x2c) = (*(int *)(param_1 + 0x1c) - iVar6) + 1;
    }
    *(char *)(*(int *)(param_1 + 0x20) + iVar3) = *param_5;
    if ((int)(*(uint (*)[2])(native_locals+24))[0] < 0) {
      *(undefined1 *)(*(int *)(param_1 + 0x20) + iVar3 + 1) = 0x2d;
      (*(uint (*)[2])(native_locals+24))[0] = -(*(uint (*)[2])(native_locals+24))[0];
    }
    else {
      *(undefined1 *)(*(int *)(param_1 + 0x20) + iVar3 + 1) = 0x2b;
    }
    iVar3 = iVar3 + 2;
    if ((int)(*(uint (*)[2])(native_locals+24))[0] < 10) {
      *(undefined1 *)(*(int *)(param_1 + 0x20) + iVar3) = 0x30;
      *(char *)(iVar3 + *(int *)(param_1 + 0x20) + 1) = (char)(*(uint (*)[2])(native_locals+24))[0] + '0';
      iVar6 = 4;
    }
    else {
      iVar6 = 10;
      for (; 0 < (int)(*(uint (*)[2])(native_locals+24))[0]; (*(uint (*)[2])(native_locals+24))[0] = (int)(*(uint (*)[2])(native_locals+24))[0] / 10) {
        (*(uchar (*)[24])(native_locals+0))[iVar6] = (char)(*(uint (*)[2])(native_locals+24))[0] + (char)((int)(*(uint (*)[2])(native_locals+24))[0] / 10) * -10 + '0';
        iVar6 = iVar6 + -1;
      }
      game_83c510d4((uchar *)(iVar3 + *(int *)(param_1 + 0x20)),(*(uchar (*)[24])(native_locals+0)) + iVar6 + 1,10 - iVar6);
      iVar6 = 0xc - iVar6;
    }
    *(int *)(param_1 + 0x40) = iVar6;
    goto LAB_83c6743c;
  }
  if ((int)(*(uint (*)[2])(native_locals+24))[0] < 0) {
    iVar6 = 0;
    if ((int)~(*(uint (*)[2])(native_locals+24))[0] < *(int *)(param_1 + 0x1c)) {
      iVar3 = *(int *)(param_1 + 0x1c) + (*(uint (*)[2])(native_locals+24))[0] + 1;
      iVar6 = 0x11;
      if (iVar3 < 0x12) {
        iVar6 = iVar3;
      }
    }
    iVar6 = game_83c674c8(uVar2,uVar4,(int *)(*(uint (*)[2])(native_locals+24)),iVar6,(*(uchar (*)[24])(native_locals+0)));
    **(undefined1 **)(param_1 + 0x20) = 0x30;
    uVar7 = 1;
    if (((0 < iVar6) || (*(int *)(param_1 + 0x10) == 0x48)) || (0 < *(int *)(param_1 + 0x1c))) {
      *(undefined1 *)(*(int *)(param_1 + 0x20) + 1) = 0x2e;
      uVar7 = 2;
      game_83c510d4((uchar *)(*(int *)(param_1 + 0x20) + 2),(*(uchar (*)[24])(native_locals+0)),iVar6);
    }
    *(undefined4 *)(param_1 + 0x3c) = uVar7;
    *(int *)(param_1 + 0x40) = iVar6;
    if (*(int *)(param_1 + 0x1c) < (int)~(*(uint (*)[2])(native_locals+24))[0]) {
      *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x1c);
    }
    else {
      *(uint *)(param_1 + 0x2c) = ~(*(uint (*)[2])(native_locals+24))[0];
    }
    if (*(int *)(param_1 + 0x1c) <= *(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x2c))
    goto LAB_83c6743c;
    iVar6 = (*(int *)(param_1 + 0x1c) - *(int *)(param_1 + 0x40)) - *(int *)(param_1 + 0x2c);
  }
  else {
    iVar6 = 0x11;
    if (*(int *)(param_1 + 0x1c) < (int)(0x10 - (*(uint (*)[2])(native_locals+24))[0])) {
      iVar6 = *(int *)(param_1 + 0x1c) + (*(uint (*)[2])(native_locals+24))[0] + 1;
    }
    iVar6 = game_83c674c8(uVar2,uVar4,(int *)(*(uint (*)[2])(native_locals+24)),iVar6,(*(uchar (*)[24])(native_locals+0)));
    if (iVar6 <= (int)((*(uint (*)[2])(native_locals+24))[0] + 1)) {
      game_83c510d4(*(uchar **)(param_1 + 0x20),(*(uchar (*)[24])(native_locals+0)),iVar6);
      *(int *)(param_1 + 0x3c) = iVar6;
      if ((*(int *)(param_1 + 0x10) == 0x48) || (0 < *(int *)(param_1 + 0x1c))) {
        *(undefined1 *)(*(int *)(param_1 + 0x20) + iVar6) = 0x2e;
        *(undefined4 *)(param_1 + 0x40) = 1;
        *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x1c);
      }
      if (iVar6 < (int)((*(uint (*)[2])(native_locals+24))[0] + 1)) {
        *(uint *)(param_1 + 0x2c) = ((*(uint (*)[2])(native_locals+24))[0] - iVar6) + 1;
      }
      goto LAB_83c6743c;
    }
    game_83c510d4(*(uchar **)(param_1 + 0x20),(*(uchar (*)[24])(native_locals+0)),(*(uint (*)[2])(native_locals+24))[0] + 1);
    *(undefined1 *)(*(int *)(param_1 + 0x20) + (*(uint (*)[2])(native_locals+24))[0] + 1) = 0x2e;
    game_83c510d4((uchar *)(*(int *)(param_1 + 0x20) + (*(uint (*)[2])(native_locals+24))[0] + 2),(*(uchar (*)[24])(native_locals+0)) + (*(uint (*)[2])(native_locals+24))[0] + 1,
                 (iVar6 - (*(uint (*)[2])(native_locals+24))[0]) + -1);
    *(uint *)(param_1 + 0x3c) = (*(uint (*)[2])(native_locals+24))[0] + 1;
    *(uint *)(param_1 + 0x40) = iVar6 - (*(uint (*)[2])(native_locals+24))[0];
    if (*(int *)(param_1 + 0x1c) <= (int)((iVar6 - (*(uint (*)[2])(native_locals+24))[0]) + -1)) goto LAB_83c6743c;
    iVar6 = (*(int *)(param_1 + 0x1c) - iVar6) + (*(uint (*)[2])(native_locals+24))[0] + 1;
  }
  *(int *)(param_1 + 0x30) = iVar6;
LAB_83c6743c:
  if (*(int *)(param_1 + 0xc) != 0x48) {
    return 0x48;
  }
  if (*(int *)(param_1 + 4) != 0x4c) {
    return 0x4c;
  }
  iVar6 = *(int *)(param_1 + 0x38) + *(int *)(param_1 + 0x3c) + *(int *)(param_1 + 0x2c) +
          *(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x30);
  if (*(int *)(param_1 + 0x18) <= iVar6) {
    return 0;
  }
  uVar2 = *(int *)(param_1 + 0x18) - iVar6;
  *(uint *)(param_1 + 0x28) = uVar2;
  return uVar2;
}
