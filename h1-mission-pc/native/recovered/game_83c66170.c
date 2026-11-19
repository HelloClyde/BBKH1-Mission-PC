#include "recovered.h"

int game_83c66170(int param_1,int param_2,uchar *param_3,int *param_4)

{
  _Alignas(16) byte native_locals[160];
  byte bVar1;
  uint uVar2;
  int iVar3;
  byte *pbVar4;
  byte *pbVar5;
  uint uVar6;
  int iVar7;



















  iVar7 = 0;
  (*(int * *)(native_locals+0)) = param_4;
  do {
    if (param_3 == (byte *)0x0) {
      return iVar7;
    }
    uVar6 = 0;
    bVar1 = *param_3;
    pbVar4 = param_3;
    while ((bVar1 != 0x25 && (bVar1 != 0))) {
      pbVar4 = pbVar4 + 1;
      uVar6 = uVar6 + 1;
      bVar1 = *pbVar4;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != uVar6) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,param_3,uVar6);
      param_2 = param_2 + uVar6;
    }
    iVar7 = iVar7 + uVar6;
    if (*pbVar4 != 0x25) {
      return iVar7;
    }
    (*(undefined4 *)(native_locals+4)) = 0x4c;
    (*(int *)(native_locals+8)) = 0x4c;
    (*(undefined4 *)(native_locals+12)) = 0x4c;
    (*(undefined4 *)(native_locals+16)) = 0x4c;
    iVar3 = 0x4c;
    do {
      pbVar5 = pbVar4;
      pbVar4 = pbVar5 + 1;
      switch(*pbVar4) {
      case 0x20:
        if ((*(int *)(native_locals+8)) == 0x4c) {
          (*(int *)(native_locals+8)) = 0x20;
        }
        break;
      default:
        iVar3 = 0x48;
        break;
      case 0x23:
        (*(undefined4 *)(native_locals+16)) = 0x48;
        break;
      case 0x2b:
        (*(int *)(native_locals+8)) = 0x2b;
        break;
      case 0x2d:
        (*(undefined4 *)(native_locals+4)) = 0x48;
        break;
      case 0x30:
        (*(undefined4 *)(native_locals+12)) = 0x48;
      }
    } while (iVar3 == 0x4c);
    if (*pbVar4 == 0x2a) {
      (*(int *)(native_locals+24)) = *(*(int * *)(native_locals+0));
      if ((*(int *)(native_locals+24)) < 0) {
        (*(undefined4 *)(native_locals+4)) = 0x48;
        (*(int *)(native_locals+24)) = -(*(int *)(native_locals+24));
      }
      pbVar4 = pbVar5 + 2;
      bVar1 = *pbVar4;
      (*(int * *)(native_locals+0)) = (*(int * *)(native_locals+0)) + 1;
    }
    else {
      (*(int *)(native_locals+24)) = 0;
      while (iVar3 = game_83c66000(*pbVar4), iVar3 != 0) {
        (*(int *)(native_locals+24)) = (*(int *)(native_locals+24)) * 10 + (uint)*pbVar4 + -0x30;
        pbVar4 = pbVar4 + 1;
      }
      bVar1 = *pbVar4;
    }
    if (bVar1 == 0x2e) {
      pbVar5 = pbVar4 + 1;
      if (*pbVar5 == 0x2a) {
        (*(int *)(native_locals+28)) = *(*(int * *)(native_locals+0));
        pbVar5 = pbVar4 + 2;
        (*(int * *)(native_locals+0)) = (*(int * *)(native_locals+0)) + 1;
        goto LAB_83c663c0;
      }
      (*(int *)(native_locals+28)) = 0;
      while (iVar3 = game_83c66000(*pbVar5), iVar3 != 0) {
        (*(int *)(native_locals+28)) = (*(int *)(native_locals+28)) * 10 + (uint)*pbVar5 + -0x30;
        pbVar5 = pbVar5 + 1;
      }
      bVar1 = *pbVar5;
    }
    else {
      (*(int *)(native_locals+28)) = -1;
      pbVar5 = pbVar4;
LAB_83c663c0:
      bVar1 = *pbVar5;
    }
    (*(uint *)(native_locals+20)) = (uint)bVar1;
    if (((*(uint *)(native_locals+20)) == 0x68) || ((*(uint *)(native_locals+20)) = (uint)*pbVar5, (*(uint *)(native_locals+20)) == 0x6c)) {
      pbVar5 = pbVar5 + 1;
    }
    else {
      (*(uint *)(native_locals+20)) = 0x4c;
    }
    param_3 = (uchar *)game_83c668bc((int *)&(*(int * *)(native_locals+0)),(char *)pbVar5,(char *)(*(uchar (*)[32])(native_locals+72)));
    for (uVar6 = (*(uint *)(native_locals+36)); 0x14 < (int)uVar6; uVar6 = uVar6 - 0x14) {
      if (param_1 == 0x53) {
        uVar2 = game_83c519c4();
        if (uVar2 != 0x14) {
          return -1;
        }
      }
      else {
        game_83c510d4((uchar *)param_2,(uchar *)s__83c78dc0,0x14);
        param_2 = param_2 + 0x14;
      }
      iVar7 = iVar7 + 0x14;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != uVar6) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,(uchar *)s__83c78dc0,uVar6);
      param_2 = param_2 + uVar6;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != (*(uint *)(native_locals+56))) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,(*(uchar (*)[32])(native_locals+72)),(*(uint *)(native_locals+56)));
      param_2 = param_2 + (*(uint *)(native_locals+56));
    }
    iVar7 = iVar7 + uVar6 + (*(uint *)(native_locals+56));
    for (uVar6 = (*(uint *)(native_locals+40)); 0x14 < (int)uVar6; uVar6 = uVar6 - 0x14) {
      if (param_1 == 0x53) {
        uVar2 = game_83c519c4();
        if (uVar2 != 0x14) {
          return -1;
        }
      }
      else {
        game_83c510d4((uchar *)param_2,(uchar *)s_00000000000000000000_83c78dd8,0x14);
        param_2 = param_2 + 0x14;
      }
      iVar7 = iVar7 + 0x14;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != uVar6) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,(uchar *)s_00000000000000000000_83c78dd8,uVar6);
      param_2 = param_2 + uVar6;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != (*(uint *)(native_locals+60))) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,(*(uchar * *)(native_locals+32)),(*(uint *)(native_locals+60)));
      param_2 = param_2 + (*(uint *)(native_locals+60));
    }
    iVar7 = iVar7 + uVar6 + (*(uint *)(native_locals+60));
    for (uVar6 = (*(uint *)(native_locals+44)); 0x14 < (int)uVar6; uVar6 = uVar6 - 0x14) {
      if (param_1 == 0x53) {
        uVar2 = game_83c519c4();
        if (uVar2 != 0x14) {
          return -1;
        }
      }
      else {
        game_83c510d4((uchar *)param_2,(uchar *)s_00000000000000000000_83c78dd8,0x14);
        param_2 = param_2 + 0x14;
      }
      iVar7 = iVar7 + 0x14;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != uVar6) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,(uchar *)s_00000000000000000000_83c78dd8,uVar6);
      param_2 = param_2 + uVar6;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != (*(uint *)(native_locals+64))) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,(*(uchar * *)(native_locals+32)) + (*(uint *)(native_locals+60)),(*(uint *)(native_locals+64)));
      param_2 = param_2 + (*(uint *)(native_locals+64));
    }
    iVar7 = iVar7 + uVar6 + (*(uint *)(native_locals+64));
    for (uVar6 = (*(uint *)(native_locals+48)); 0x14 < (int)uVar6; uVar6 = uVar6 - 0x14) {
      if (param_1 == 0x53) {
        uVar2 = game_83c519c4();
        if (uVar2 != 0x14) {
          return -1;
        }
      }
      else {
        game_83c510d4((uchar *)param_2,(uchar *)s_00000000000000000000_83c78dd8,0x14);
        param_2 = param_2 + 0x14;
      }
      iVar7 = iVar7 + 0x14;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != uVar6) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,(uchar *)s_00000000000000000000_83c78dd8,uVar6);
      param_2 = param_2 + uVar6;
    }
    iVar7 = iVar7 + uVar6;
    for (uVar6 = (*(uint *)(native_locals+52)); 0x14 < (int)uVar6; uVar6 = uVar6 - 0x14) {
      if (param_1 == 0x53) {
        uVar2 = game_83c519c4();
        if (uVar2 != 0x14) {
          return -1;
        }
      }
      else {
        game_83c510d4((uchar *)param_2,(uchar *)s__83c78dc0,0x14);
        param_2 = param_2 + 0x14;
      }
      iVar7 = iVar7 + 0x14;
    }
    if (param_1 == 0x53) {
      uVar2 = game_83c519c4();
      if (uVar2 != uVar6) {
        return -1;
      }
    }
    else {
      game_83c510d4((uchar *)param_2,(uchar *)s__83c78dc0,uVar6);
      param_2 = param_2 + uVar6;
    }
    iVar7 = iVar7 + uVar6;
  } while( true );
}
