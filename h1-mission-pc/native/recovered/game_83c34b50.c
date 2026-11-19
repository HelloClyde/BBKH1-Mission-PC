#include "recovered.h"

uint game_83c34b50(uchar param_1,short param_2,uint param_3)

{
  _Alignas(16) byte native_locals[64];
  ushort uVar1;
  bool bVar2;
  char cVar3;
  uint uVar4;
  uint argument1;
  undefined3 extraout_var;
  int iVar5;
  uint uVar6;
  uint unaff_s0;
  uint uVar7;
  uint uVar8;





  uVar7 = 0;
  if (param_1 == '\x02') {
    unaff_s0 = 0;
    uVar4 = 0;
    while ((&DAT_83caa9b0)[unaff_s0 * 0x54 + uVar4 * 0x40] != param_2) {
      unaff_s0 = unaff_s0 + 1 & 0xffff;
      uVar4 = unaff_s0 << 1;
      if (0x31 < unaff_s0) {
        return uVar4;
      }
    }
    bVar2 = unaff_s0 < 0x32;
LAB_83c35424:
    if (!bVar2) {
      return 0;
    }
  }
  else if (param_1 < 3) {
    if (param_1 == '\x01') {
      unaff_s0 = 0;
      uVar4 = 0;
      while ((&DAT_83cc6620)[(uVar4 * 4 + unaff_s0 * -5) * 4] != param_2) {
        unaff_s0 = unaff_s0 + 1 & 0xffff;
        uVar4 = unaff_s0 << 6;
        if (4 < unaff_s0) {
          return uVar4;
        }
      }
      bVar2 = unaff_s0 < 5;
      goto LAB_83c35424;
    }
  }
  else if (param_1 == '\x03') {
    unaff_s0 = 0;
    uVar4 = 0;
    while( true ) {
      iVar5 = uVar4 * 8 + unaff_s0 * 7;
      if ((&DAT_83cdc910)[iVar5 * 2] == param_2) break;
      unaff_s0 = unaff_s0 + 1 & 0xffff;
      uVar4 = unaff_s0 << 1;
      if (0x13 < unaff_s0) {
        return uVar4;
      }
    }
    game_83c2dd50(*(short *)(&DAT_83cdc92e + iVar5 * 4));
    bVar2 = unaff_s0 < 0x14;
    goto LAB_83c35424;
  }
  if (param_1 == '\x03') {
    iVar5 = unaff_s0 * 0x5c;
    *(undefined2 *)(&DAT_83cdc936 + iVar5) = 10;
    (&DAT_83cdc925)[iVar5] = 1;
    (&DAT_83cdc921)[iVar5] = 0;
    uVar4 = game_83c2dd50(*(short *)(&DAT_83cdc92e + iVar5));
    if (uVar4 == 0) {
      return 0;
    }
    uVar4 = game_83c1cfe0((uint)*(ushort *)(uVar4 + 8),(uint)*(ushort *)(uVar4 + 4),
                         (uint)*(ushort *)(uVar4 + 6),1);
    if (3 < (uVar4 & 0xff) >> 3) {
      game_83c2c240(*(short *)(&DAT_83cdc92a + iVar5),*(short *)(&DAT_83cdc92c + iVar5),&(*(ushort *)(native_locals+0)),
                   &(*(ushort *)(native_locals+2)));
      game_83c2c240(DAT_83cc66ce,DAT_83cc66d0,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
      uVar4 = game_83c11024((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)));
      game_83c356a4(param_2,(uchar)uVar4);
    }
  }
  DAT_83cc66cb = 10;
  DAT_83cc66a9 = 0;
  DAT_83cc66ca = 1;
  game_83c2e9f0();
  uVar4 = (*h1_gui->api_898)();
  if (uVar4 == 0) {
    return 0;
  }
  (*h1_gui->api_900)(0x15f9fc,uVar4);
  (*h1_gui->api_8fc)(0,uVar4);
  (*h1_gui->api_908)(0,uVar4);
  argument1 = (*h1_gui->api_898)();
  if (argument1 == 0) {
    return 0;
  }
  (*h1_gui->api_900)(0x15f9fc,argument1);
  (*h1_gui->api_8fc)(0,argument1);
  (*h1_gui->api_908)(0,argument1);
  (*h1_gui->api_8a0)(uVar4,0);
  (*h1_gui->api_8a0)(argument1,uVar4);
  cVar3 = game_83c12e04(DAT_83c6b068 + DAT_83c6b074,
                       (int)(((uint)DAT_83c6b06a + (uint)DAT_83c6b076) * 0x10000) >> 0x10,
                       DAT_83c6b068 + DAT_83c6b078,
                       (int)(((uint)DAT_83c6b06a + (uint)DAT_83c6b07a) * 0x10000) >> 0x10,param_3,
                       '\x03');
  game_83c37b40(99,'\x01',0x16);
  uVar8 = (uint)DAT_83c793a8;
  resource_draw(uVar8,DAT_83c6b068,DAT_83c6b06a,DAT_83c6b06c,DAT_83c6b06e,0,0,uVar4,1);
  if (param_1 == '\x02') {
    uVar1 = *(ushort *)(&DAT_83caa9ec + unaff_s0 * 0x1a8);
LAB_83c35278:
    uVar6 = (uint)uVar1;
    if (uVar6 == 0) goto LAB_83c34dec;
  }
  else {
    if (2 < param_1) {
      if (param_1 != '\x03') goto LAB_83c34dec;
      uVar1 = *(ushort *)(&DAT_83cdc93c + unaff_s0 * 0x5c);
      goto LAB_83c35278;
    }
    if ((param_1 != '\x01') ||
       (uVar6 = (uint)*(ushort *)(&DAT_83cc66ae + unaff_s0 * 0x7d8),
       *(short *)(&DAT_83cc66ae + unaff_s0 * 0x7d8) == 0)) goto LAB_83c34dec;
  }
  resource_draw(uVar6,DAT_83c6b068 + DAT_83c6b070,DAT_83c6b06a + DAT_83c6b072,0x20,0x20,0,0,uVar4,1);
LAB_83c34dec:
  (*h1_gui->api_900)(0,uVar4);
  (*h1_gui->api_8fc)(0xffffff,uVar4);
  if (CONCAT31(extraout_var,cVar3) != 0) {
    do {
      resource_draw(uVar8,DAT_83c6b068 + DAT_83c6b074,DAT_83c6b06a + DAT_83c6b076,
                   (DAT_83c6b078 - DAT_83c6b074) + 1,(DAT_83c6b07a - DAT_83c6b076) + 1,DAT_83c6b074,
                   DAT_83c6b076,uVar4,1);
      (*h1_gui->api_900)(0,uVar4);
      game_83c12f20(DAT_83c6b068 + DAT_83c6b074,DAT_83c6b06a + DAT_83c6b076,
                   DAT_83c6b068 + DAT_83c6b078,DAT_83c6b06a + DAT_83c6b07a,param_3,(uchar)uVar7,
                   uVar4,'\x03',1);
      (*h1_gui->api_900)(0,uVar4);
      uVar7 = uVar7 + 6 & 0xff;
      (*h1_gui->api_8a0)(0,uVar4);
      game_83c15ec4();
    } while (uVar7 < CONCAT31(extraout_var,cVar3));
  }
  (*h1_gui->api_8a0)(0,argument1);
  (*h1_gui->api_89c)(uVar4);
  (*h1_gui->api_89c)(argument1);
  if ((&DAT_83cc1080)[uVar8] != '\0') {
    (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar8 * 0xc));
    (&DAT_83cc1080)[uVar8] = '\0';
  }
  if (param_1 == '\x02') {
    uVar7 = unaff_s0 * 0x1a8;
    uVar4 = (uint)*(ushort *)(&DAT_83caa9ec + uVar7);
    if (uVar4 == 0) {
      return uVar7;
    }
    if ((&DAT_83cc1080)[uVar4] == '\0') {
      return 0;
    }
    uVar4 = (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar4 * 0xc));
    uVar7 = (uint)*(ushort *)(&DAT_83caa9ec + uVar7);
  }
  else if (param_1 < 3) {
    if (param_1 != '\x01') {
      return 1;
    }
    uVar7 = unaff_s0 * 0x7d8;
    iVar5 = (int)*(short *)(&DAT_83cc66ae + uVar7);
    if (iVar5 == 0) {
      return uVar7;
    }
    if ((&DAT_83cc1080)[iVar5] == '\0') {
      return 0;
    }
    uVar4 = (*h1_gui->api_990)((uint)(&DAT_83c7e860 + iVar5 * 0xc));
    uVar7 = (uint)*(short *)(&DAT_83cc66ae + uVar7);
  }
  else {
    if (param_1 != '\x03') {
      return 3;
    }
    uVar7 = unaff_s0 * 0x5c;
    uVar4 = (uint)*(ushort *)(&DAT_83cdc93c + uVar7);
    if (uVar4 == 0) {
      return uVar7;
    }
    if ((&DAT_83cc1080)[uVar4] == '\0') {
      return 0;
    }
    uVar4 = (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar4 * 0xc));
    uVar7 = (uint)*(ushort *)(&DAT_83cdc93c + uVar7);
  }
  (&DAT_83cc1080)[uVar7] = 0;
  return uVar4;
}
