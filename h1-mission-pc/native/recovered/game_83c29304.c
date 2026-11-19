#include "recovered.h"

uint game_83c29304(short *param_1)

{
  _Alignas(16) byte native_locals[72];
  byte bVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  short sVar7;
  short sVar8;
  int iVar9;
  uint uVar10;













  if (*(char *)((int)param_1 + 0x15) == '\0') {
    return 0;
  }
  *(undefined1 *)((int)param_1 + 0x15) = 0;
  uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x37);
  uVar10 = 0x10;
  if (uVar3 == 0) {
    uVar3 = 8;
  }
  else {
    uVar10 = (uVar3 & 0x7f) << 1;
  }
  if (*(char *)(*(int *)(param_1 + 0xe) + 0x3c) == '\0') {
    game_83c13b70((uchar)param_1[8],&(*(uint *)(native_locals+24)),&(*(uint *)(native_locals+28)));
    uVar5 = game_83c687c0((int)param_1[4]);
    bVar1 = *(byte *)(param_1 + 9);
    uVar6 = game_83c687c0(bVar1 * uVar10);
    uVar6 = game_83c682b0(uVar6,(*(uint *)(native_locals+28)));
    uVar5 = game_83c681dc(uVar5,uVar6);
    uVar5 = game_83c68880(uVar5);
    param_1[1] = (short)uVar5;
    uVar5 = game_83c687c0((int)param_1[5]);
    uVar3 = game_83c687c0(bVar1 * uVar3);
    uVar3 = game_83c682b0(uVar3,(*(uint *)(native_locals+24)));
    uVar3 = game_83c681dc(uVar5,uVar3);
    uVar3 = game_83c68880(uVar3);
    param_1[2] = (short)uVar3;
    goto switchD_83c29b30_default;
  }
  uVar3 = game_83c67e00();
  iVar4 = game_83c67de0((int)uVar3 % 100);
  if (0x31 < iVar4) goto switchD_83c29b30_default;
  bVar1 = *(byte *)(param_1 + 8);
  uVar3 = game_83c67e00();
  iVar4 = game_83c67de0((int)uVar3 % 5);
  iVar4 = bVar1 / 9 + iVar4;
  iVar9 = iVar4 + 6;
  iVar4 = iVar4 + 0xd;
  if (-1 < iVar9) {
    iVar4 = iVar9;
  }
  switch(iVar9 + (iVar4 >> 3) * -8 & 0xff) {
  case 0:
    sVar8 = param_1[2] + (ushort)*(byte *)(*(int *)(param_1 + 0xe) + 0x37);
    break;
  case 1:
    iVar4 = *(int *)(param_1 + 0xe);
    sVar8 = param_1[2];
    sVar7 = param_1[1] + (ushort)*(byte *)(iVar4 + 0x37) * -2;
    goto LAB_83c29b7c;
  case 2:
    sVar8 = param_1[1] + (ushort)*(byte *)(*(int *)(param_1 + 0xe) + 0x37) * -2;
    goto LAB_83c29ba4;
  case 3:
    iVar4 = *(int *)(param_1 + 0xe);
    sVar8 = param_1[2];
    sVar7 = param_1[1] + (ushort)*(byte *)(iVar4 + 0x37) * -2;
    goto LAB_83c29bc4;
  case 4:
    sVar8 = param_1[2] - (ushort)*(byte *)(*(int *)(param_1 + 0xe) + 0x37);
    break;
  case 5:
    iVar4 = *(int *)(param_1 + 0xe);
    sVar8 = param_1[2];
    sVar7 = param_1[1] + (ushort)*(byte *)(iVar4 + 0x37) * 2;
LAB_83c29bc4:
    param_1[1] = sVar7;
    sVar8 = sVar8 - (ushort)*(byte *)(iVar4 + 0x37);
    goto LAB_83c29b88;
  case 6:
    sVar8 = param_1[1] + (ushort)*(byte *)(*(int *)(param_1 + 0xe) + 0x37) * 2;
LAB_83c29ba4:
    param_1[1] = sVar8;
    goto switchD_83c29b30_default;
  case 7:
    iVar4 = *(int *)(param_1 + 0xe);
    sVar8 = param_1[2];
    sVar7 = param_1[1] + (ushort)*(byte *)(iVar4 + 0x37) * 2;
LAB_83c29b7c:
    param_1[1] = sVar7;
    sVar8 = sVar8 + (ushort)*(byte *)(iVar4 + 0x37);
LAB_83c29b88:
    param_1[2] = sVar8;
  default:
    goto switchD_83c29b30_default;
  }
  param_1[2] = sVar8;
switchD_83c29b30_default:
  game_83c2c240(param_1[1],param_1[2],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
  game_83c21d20(*param_1);
  uVar3 = game_83c2dd50(*(short *)(*(int *)(param_1 + 0xe) + 0x44));
  iVar4 = game_83c23ca0('\x04',(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],uVar3,(uint)param_1);
  iVar9 = *(int *)(param_1 + 0xe);
  *param_1 = (short)iVar4;
  if (uVar10 == 0) {
    trap(7);
  }
  if ((uint)*(byte *)(param_1 + 0xc) < *(byte *)(iVar9 + 0x3a) / uVar10) {
    *(byte *)(param_1 + 0xc) = *(byte *)(param_1 + 0xc) + 1;
  }
  else {
    *(undefined1 *)(param_1 + 0xc) = 0;
    if (*(char *)((int)param_1 + 0x13) != '\x03') {
      bVar1 = *(byte *)(iVar9 + 0x3b) >> 1;
      bVar2 = *(byte *)(iVar9 + 0x3a) >> 1;
      (*(short *)(native_locals+14)) = param_1[2] + (ushort)bVar1;
      (*(short *)(native_locals+12)) = param_1[1] + (ushort)bVar2;
      (*(short *)(native_locals+10)) = param_1[2] - (ushort)bVar1;
      (*(ushort *)(native_locals+8)) = param_1[1] - (ushort)bVar2;
      if ((char)param_1[0xd] == '\x01') {
        uVar3 = 0;
        if (*(char *)(iVar9 + 0xd) == '\x01') {
          if (*(char *)(iVar9 + 0xf) == '\x01') {
            uVar3 = 0;
            iVar4 = 0;
            do {
              iVar4 = iVar4 * 0x10 + uVar3 * 0x15;
              if (((&DAT_83caa9b0)[iVar4 * 4] != 0) && ((&DAT_83caa9c8)[iVar4 * 4] != 0)) {
                (*(short *)(native_locals+22)) = (&DAT_83caa9f2)[iVar4 * 4] + 2;
                (*(short *)(native_locals+20)) = (&DAT_83caa9f0)[iVar4 * 4] + 2;
                (*(short *)(native_locals+18)) = (&DAT_83caa9f2)[iVar4 * 4] + -2;
                (*(ushort *)(native_locals+16)) = (&DAT_83caa9f0)[iVar4 * 4] - 2;
                uVar10 = game_83c16288(&(*(ushort *)(native_locals+8)),&(*(ushort *)(native_locals+16)));
                if (uVar10 != 0) {
                  game_83c2a84c((int)param_1,(ushort)uVar3);
                }
              }
              uVar3 = uVar3 + 1 & 0xffff;
              iVar4 = uVar3 << 1;
            } while (uVar3 < 0x32);
          }
          else if (*(char *)(iVar9 + 0xf) == '\x02') {
            uVar3 = 0;
            iVar4 = 0;
            do {
              iVar4 = iVar4 * 0x10 + uVar3 * 0x15;
              if (((&DAT_83caa9b0)[iVar4 * 4] != 0) && ((&DAT_83caa9c8)[iVar4 * 4] != 0)) {
                (*(short *)(native_locals+22)) = (&DAT_83caa9f2)[iVar4 * 4] + 2;
                (*(short *)(native_locals+20)) = (&DAT_83caa9f0)[iVar4 * 4] + 2;
                (*(short *)(native_locals+18)) = (&DAT_83caa9f2)[iVar4 * 4] + -2;
                (*(ushort *)(native_locals+16)) = (&DAT_83caa9f0)[iVar4 * 4] - 2;
                uVar10 = game_83c16288(&(*(ushort *)(native_locals+8)),&(*(ushort *)(native_locals+16)));
                if (uVar10 != 0) {
                  game_83c2a84c((int)param_1,(ushort)uVar3);
                }
              }
              uVar3 = uVar3 + 1 & 0xffff;
              iVar4 = uVar3 << 1;
            } while (uVar3 < 0x32);
            uVar3 = 0;
            iVar4 = 0;
            do {
              iVar4 = iVar4 * 4 + uVar3 * -5;
              if (((&DAT_83cc6620)[iVar4 * 4] != 0) && ((&DAT_83cc667a)[iVar4 * 4] != 0)) {
                (*(short *)(native_locals+22)) = (&DAT_83cc66d0)[iVar4 * 4] + 2;
                (*(short *)(native_locals+20)) = (&DAT_83cc66ce)[iVar4 * 4] + 2;
                (*(short *)(native_locals+18)) = (&DAT_83cc66d0)[iVar4 * 4] + -2;
                (*(ushort *)(native_locals+16)) = (&DAT_83cc66ce)[iVar4 * 4] - 2;
                uVar10 = game_83c16288(&(*(ushort *)(native_locals+8)),&(*(ushort *)(native_locals+16)));
                if (uVar10 != 0) {
                  game_83c2a84c((int)param_1,(ushort)uVar3);
                }
              }
              uVar3 = uVar3 + 1 & 0xffff;
              iVar4 = uVar3 << 6;
            } while (uVar3 < 5);
          }
        }
        else {
          iVar4 = 0;
          do {
            iVar4 = iVar4 * 4 + uVar3 * -5;
            if (((&DAT_83cc6620)[iVar4 * 4] != 0) && ((&DAT_83cc667a)[iVar4 * 4] != 0)) {
              (*(short *)(native_locals+22)) = (&DAT_83cc66d0)[iVar4 * 4] + 2;
              (*(short *)(native_locals+20)) = (&DAT_83cc66ce)[iVar4 * 4] + 2;
              (*(short *)(native_locals+18)) = (&DAT_83cc66d0)[iVar4 * 4] + -2;
              (*(ushort *)(native_locals+16)) = (&DAT_83cc66ce)[iVar4 * 4] - 2;
              uVar10 = game_83c16288(&(*(ushort *)(native_locals+8)),&(*(ushort *)(native_locals+16)));
              if (uVar10 != 0) {
                game_83c2a84c((int)param_1,(ushort)uVar3);
              }
            }
            uVar3 = uVar3 + 1 & 0xffff;
            iVar4 = uVar3 << 6;
          } while (uVar3 < 5);
        }
      }
      else {
        uVar3 = 0;
        if (*(char *)(iVar9 + 0xd) == '\x01') {
          if (*(char *)(iVar9 + 0xf) == '\x01') {
            uVar3 = 0;
            iVar4 = 0;
            do {
              iVar4 = iVar4 * 4 + uVar3 * -5;
              if (((&DAT_83cc6620)[iVar4 * 4] != 0) && ((&DAT_83cc667a)[iVar4 * 4] != 0)) {
                (*(short *)(native_locals+22)) = (&DAT_83cc66d0)[iVar4 * 4] + 2;
                (*(short *)(native_locals+20)) = (&DAT_83cc66ce)[iVar4 * 4] + 2;
                (*(short *)(native_locals+18)) = (&DAT_83cc66d0)[iVar4 * 4] + -2;
                (*(ushort *)(native_locals+16)) = (&DAT_83cc66ce)[iVar4 * 4] - 2;
                uVar10 = game_83c16288(&(*(ushort *)(native_locals+8)),&(*(ushort *)(native_locals+16)));
                if (uVar10 != 0) {
                  game_83c2a84c((int)param_1,(ushort)uVar3);
                }
              }
              uVar3 = uVar3 + 1 & 0xffff;
              iVar4 = uVar3 << 6;
            } while (uVar3 < 5);
          }
          else if (*(char *)(iVar9 + 0xf) == '\x02') {
            uVar3 = 0;
            iVar4 = 0;
            do {
              iVar4 = iVar4 * 4 + uVar3 * -5;
              if (((&DAT_83cc6620)[iVar4 * 4] != 0) && ((&DAT_83cc667a)[iVar4 * 4] != 0)) {
                (*(short *)(native_locals+22)) = (&DAT_83cc66d0)[iVar4 * 4] + 2;
                (*(short *)(native_locals+20)) = (&DAT_83cc66ce)[iVar4 * 4] + 2;
                (*(short *)(native_locals+18)) = (&DAT_83cc66d0)[iVar4 * 4] + -2;
                (*(ushort *)(native_locals+16)) = (&DAT_83cc66ce)[iVar4 * 4] - 2;
                uVar10 = game_83c16288(&(*(ushort *)(native_locals+8)),&(*(ushort *)(native_locals+16)));
                if (uVar10 != 0) {
                  game_83c2a84c((int)param_1,(ushort)uVar3);
                }
              }
              uVar3 = uVar3 + 1 & 0xffff;
              iVar4 = uVar3 << 6;
            } while (uVar3 < 5);
            uVar3 = 0;
            iVar4 = 0;
            do {
              iVar4 = iVar4 * 0x10 + uVar3 * 0x15;
              if (((&DAT_83caa9b0)[iVar4 * 4] != 0) && ((&DAT_83caa9c8)[iVar4 * 4] != 0)) {
                (*(short *)(native_locals+22)) = (&DAT_83caa9f2)[iVar4 * 4] + 2;
                (*(short *)(native_locals+20)) = (&DAT_83caa9f0)[iVar4 * 4] + 2;
                (*(short *)(native_locals+18)) = (&DAT_83caa9f2)[iVar4 * 4] + -2;
                (*(ushort *)(native_locals+16)) = (&DAT_83caa9f0)[iVar4 * 4] - 2;
                uVar10 = game_83c16288(&(*(ushort *)(native_locals+8)),&(*(ushort *)(native_locals+16)));
                if (uVar10 != 0) {
                  game_83c2a84c((int)param_1,(ushort)uVar3);
                }
              }
              uVar3 = uVar3 + 1 & 0xffff;
              iVar4 = uVar3 << 1;
            } while (uVar3 < 0x32);
          }
        }
        else {
          iVar4 = 0;
          do {
            iVar4 = iVar4 * 0x10 + uVar3 * 0x15;
            if (((&DAT_83caa9b0)[iVar4 * 4] != 0) && ((&DAT_83caa9c8)[iVar4 * 4] != 0)) {
              (*(short *)(native_locals+22)) = (&DAT_83caa9f2)[iVar4 * 4] + 2;
              (*(short *)(native_locals+20)) = (&DAT_83caa9f0)[iVar4 * 4] + 2;
              (*(short *)(native_locals+18)) = (&DAT_83caa9f2)[iVar4 * 4] + -2;
              (*(ushort *)(native_locals+16)) = (&DAT_83caa9f0)[iVar4 * 4] - 2;
              uVar10 = game_83c16288(&(*(ushort *)(native_locals+8)),&(*(ushort *)(native_locals+16)));
              if (uVar10 != 0) {
                game_83c2a84c((int)param_1,(ushort)uVar3);
              }
            }
            uVar3 = uVar3 + 1 & 0xffff;
            iVar4 = uVar3 << 1;
          } while (uVar3 < 0x32);
        }
      }
    }
  }
  return 0;
}
