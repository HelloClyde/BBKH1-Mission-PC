#include "recovered.h"

uint game_83c2813c(short param_1,short param_2,int param_3,uint param_4,uchar param_5,uint param_6)

{
  _Alignas(16) byte native_locals[80];
  byte bVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;






  uVar3 = (uint)*(byte *)(param_3 + 0x37);
  iVar11 = (int)param_1;
  (*(uint *)(native_locals+12)) = (uint)param_5;
  (*(uint *)(native_locals+8)) = param_4 & 0xff;
  if (uVar3 == 0) {
    iVar7 = 0x10;
    uVar3 = 8;
  }
  else {
    iVar7 = (uVar3 & 0x7f) << 1;
  }
  game_83c13b70((uchar)param_4,&(*(uint *)(native_locals+0)),&(*(uint *)(native_locals+4)));
  bVar1 = *(byte *)(param_3 + 0x33);
  uVar4 = game_83c687c0((uint)bVar1 * iVar7);
  uVar4 = game_83c682b0(uVar4,(*(uint *)(native_locals+4)));
  uVar3 = game_83c687c0(bVar1 * uVar3);
  uVar3 = game_83c682b0(uVar3,(*(uint *)(native_locals+0)));
  if (*(char *)(param_3 + 0x35) == '\0') {
    uVar9 = (uint)*(byte *)(param_3 + 0x34);
  }
  else {
    uVar9 = game_83c67e00();
    iVar7 = *(byte *)(param_3 + 0x34) + 1;
    if (iVar7 == 0) {
      trap(7);
    }
    uVar9 = game_83c67de0((int)uVar9 % iVar7);
    uVar9 = uVar9 & 0xff;
  }
  uVar10 = 0;
  if (uVar9 != 0) {
    (*(uint *)(native_locals+16)) = game_83c68730(uVar4,0);
    do {
      if ((int)(*(uint *)(native_locals+16)) < 0) {
        uVar5 = game_83c67e00();
        uVar6 = game_83c682b0(uVar4,DAT_83c79130);
        uVar6 = game_83c68880(uVar6);
        iVar7 = game_83c67de0((int)(short)uVar6);
        if (iVar7 + 1 == 0) {
          trap(7);
        }
        iVar7 = game_83c67de0((int)uVar5 % (iVar7 + 1));
        iVar7 = iVar7 * -0x20;
      }
      else {
        uVar5 = game_83c67e00();
        uVar6 = game_83c682b0(uVar4,DAT_83c79130);
        uVar6 = game_83c68880(uVar6);
        iVar7 = (short)uVar6 + 1;
        if (iVar7 == 0) {
          trap(7);
        }
        iVar7 = game_83c67de0((int)uVar5 % iVar7);
        iVar7 = iVar7 * 0x20;
      }
      uVar5 = (*(uint *)(native_locals+4));
      uVar6 = game_83c682b0((*(uint *)(native_locals+4)),DAT_83c79134);
      uVar6 = game_83c68880(uVar6);
      iVar7 = (uVar6 + iVar11 + iVar7) * 0x10000;
      iVar8 = iVar7 >> 0x10;
      uVar6 = game_83c68610(uVar4,0);
      if (uVar6 == 0) {
        uVar5 = game_83c68730(uVar3,0);
        if ((int)uVar5 < 0) {
          uVar5 = game_83c67e00();
          uVar6 = game_83c682b0(uVar3,DAT_83c79138);
          uVar6 = game_83c68880(uVar6);
          iVar8 = game_83c67de0((int)(short)uVar6);
          if (iVar8 + 1 == 0) {
            trap(7);
          }
          iVar8 = game_83c67de0((int)uVar5 % (iVar8 + 1));
          sVar2 = (short)iVar8 * -0x10;
        }
        else {
          uVar5 = game_83c67e00();
          uVar6 = game_83c682b0(uVar3,DAT_83c79138);
          uVar6 = game_83c68880(uVar6);
          iVar8 = (short)uVar6 + 1;
          if (iVar8 == 0) {
            trap(7);
          }
          iVar8 = game_83c67de0((int)uVar5 % iVar8);
          sVar2 = (short)iVar8 * 0x10;
        }
        uVar5 = game_83c682b0((*(uint *)(native_locals+0)),DAT_83c7913c);
        uVar5 = game_83c68880(uVar5);
        sVar2 = (short)uVar5 + param_2 + sVar2;
      }
      else {
        uVar6 = game_83c68730(uVar3,0);
        if ((int)uVar6 < 0) {
          uVar6 = game_83c687c0(iVar8 - iVar11);
          uVar6 = game_83c682b0(uVar6,(*(uint *)(native_locals+0)));
          uVar5 = game_83c684a0(uVar6,uVar5);
          uVar5 = game_83c68880(uVar5);
          iVar8 = game_83c67de0((int)(short)uVar5);
          sVar2 = param_2 - (short)iVar8;
        }
        else {
          uVar6 = game_83c687c0(iVar8 - iVar11);
          uVar6 = game_83c682b0(uVar6,(*(uint *)(native_locals+0)));
          uVar5 = game_83c684a0(uVar6,uVar5);
          uVar5 = game_83c68880(uVar5);
          iVar8 = game_83c67de0((int)(short)uVar5);
          sVar2 = param_2 + (short)iVar8;
        }
      }
      uVar5 = game_83c26810((short)((uint)iVar7 >> 0x10),sVar2,param_3,(uchar)(*(uint *)(native_locals+8)),0,
                           (uchar)(*(uint *)(native_locals+12)),'\0',param_6,0);
      if (uVar5 == 0) {
        return 0;
      }
      uVar10 = uVar10 + 1 & 0xff;
    } while (uVar10 < uVar9);
  }
  return 1;
}
