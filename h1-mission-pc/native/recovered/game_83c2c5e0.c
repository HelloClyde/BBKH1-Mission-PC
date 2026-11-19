#include "recovered.h"

uint game_83c2c5e0(uint param_1,char param_2)

{
  _Alignas(16) byte native_locals[64];
  short sVar1;
  short sVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  short *psVar8;
  uint uVar9;







  uVar9 = param_1 & 0xff;
  iVar6 = uVar9 * 0x7d8;
  iVar5 = iVar6 + (uint)(byte)(&DAT_83cc66a1)[iVar6] * 0x48;
  if ((((&DAT_83cc682a)[iVar5] != '\0') && ((&DAT_83cc6855)[iVar5] == '\x01')) && (param_2 != -1)) {
    (&DAT_83cc682a)[iVar5] = 0;
    (&DAT_83cc66a8)[iVar6] = param_2;
  }
  iVar6 = uVar9 * 0x7d8;
  iVar5 = iVar6 + (uint)(byte)(&DAT_83cc66a1)[iVar6] * 0x48;
  if (((&DAT_83cc682a)[iVar5] != '\0') && ((&DAT_83cc6855)[iVar5] == '\x02')) {
    if (param_2 != -1) {
      (&DAT_83cc66a8)[iVar6] = param_2;
    }
    (&DAT_83cc66ad)[iVar6] = (&DAT_83cc66a8)[iVar6] * '\t';
    return 0;
  }
  iVar5 = uVar9 * 0x7d8;
  if ('\n' < (char)(&DAT_83cc66a9)[iVar5]) {
    return 0;
  }
  if (*(ushort *)(&DAT_83cc6670 + iVar5) / 0x14 < 7) {
    if ((int)(uint)(byte)(&DAT_83cc66ab)[iVar5] <
        (int)(6 - *(ushort *)(&DAT_83cc6670 + iVar5) / 0x14)) {
      (&DAT_83cc66ab)[iVar5] = (&DAT_83cc66ab)[iVar5] + 1;
      return 0;
    }
    (&DAT_83cc66ab)[iVar5] = 1;
  }
  if (param_2 == -1) {
    iVar5 = uVar9 * 0x7d8;
    if (((&DAT_83cc66ca)[iVar5] & 1) == 0) {
      (&DAT_83cc66ca)[iVar5] = 1;
      (&DAT_83cc66cb)[iVar5] = 10;
      (&DAT_83cc66a9)[iVar5] = 0;
      DAT_83c79240 = '\x01';
    }
    if ((char)(&DAT_83cc66cb)[iVar5] < '\x01') {
      if (DAT_83c79240 == '\x01') {
        if ('\x01' < (char)(&DAT_83cc66a9)[iVar5]) {
          DAT_83c79240 = 2;
          return 0;
        }
        cVar3 = (&DAT_83cc66a9)[iVar5] + '\x01';
      }
      else {
        if ((char)(&DAT_83cc66a9)[iVar5] < '\x01') {
          DAT_83c79240 = 1;
          return 0;
        }
        cVar3 = (&DAT_83cc66a9)[iVar5] + -1;
      }
      (&DAT_83cc66a9)[iVar5] = cVar3;
      (&DAT_83cc66cb)[iVar5] = 10;
      return 0;
    }
    (&DAT_83cc66cb)[iVar5] = (&DAT_83cc66cb)[iVar5] + -1;
    return 0;
  }
  iVar5 = uVar9 * 0x7d8;
  if (((&DAT_83cc66ca)[iVar5] & 2) == 0) {
    (&DAT_83cc66ca)[iVar5] = 2;
    (&DAT_83cc66a9)[iVar5] = 3;
  }
  if ((uVar9 == 0) && (DAT_83cc66a8 != param_2)) {
    DAT_83cc66b2 = '\0';
  }
  iVar5 = uVar9 * 0x7d8;
  (&DAT_83cc66a8)[iVar5] = param_2;
  if (uVar9 == 0) {
    DAT_83cc66b2 = DAT_83cc66b2 + '\x01';
  }
  cVar3 = (&DAT_83cc66a9)[iVar5];
  (&DAT_83cc66b1)[iVar5] = 1;
  (&DAT_83cc66a9)[iVar5] = cVar3 + '\x01';
  if ('\n' < (char)(cVar3 + '\x01')) {
    (&DAT_83cc66a9)[iVar5] = 3;
    (&DAT_83cc66a0)[iVar5] = 0;
  }
  if ((&DAT_83cc6dcb)[iVar5] == '\0') {
    uVar4 = game_83c2d2d0(param_2,(&DAT_83cc66ce)[uVar9 * 0x3ec],(&DAT_83cc66d0)[uVar9 * 0x3ec],
                         (&DAT_83cc6623)[iVar5]);
    if (uVar4 == 0) {
      return 0xff;
    }
    if (uVar4 == 1) {
      game_83c2d0a0(param_2,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    }
    else {
      game_83c2d138(param_2,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)),(char)uVar4 + -1);
    }
    psVar8 = &DAT_83cc66d0 + uVar9 * 0x3ec;
    game_83c2c240((&DAT_83cc66ce)[uVar9 * 0x3ec],*psVar8,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    sVar1 = (&DAT_83cc66ce)[uVar9 * 0x3ec];
    sVar2 = *psVar8;
    (&DAT_83cc66ce)[uVar9 * 0x3ec] = sVar1 + (*(ushort *)(native_locals+8));
    *psVar8 = sVar2 + (*(ushort (*)[3])(native_locals+10))[0];
    game_83c2c240(sVar1 + (*(ushort *)(native_locals+8)),sVar2 + (*(ushort (*)[3])(native_locals+10))[0],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  }
  else {
    uVar4 = game_83c2cce0(uVar9,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    if (uVar4 == 0) {
      uVar4 = game_83c2d2d0(param_2,(&DAT_83cc66ce)[uVar9 * 0x3ec],(&DAT_83cc66d0)[uVar9 * 0x3ec],
                           (&DAT_83cc6623)[iVar5]);
      uVar7 = 0xff;
      if (uVar4 == 0) goto LAB_83c2ca0c;
      if (uVar4 == 1) {
        game_83c2d0a0(param_2,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
      }
      else {
        game_83c2d138(param_2,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)),(char)uVar4 + -1);
      }
      (&DAT_83cc6dcb)[uVar9 * 0x7d8] = 0;
    }
    else if (uVar4 == 2) {
      uVar7 = 1;
LAB_83c2ca0c:
      (&DAT_83cc6dcb)[iVar5] = 0;
      return uVar7;
    }
    psVar8 = &DAT_83cc66d0 + uVar9 * 0x3ec;
    game_83c2c240((&DAT_83cc66ce)[uVar9 * 0x3ec],*psVar8,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    sVar1 = (&DAT_83cc66ce)[uVar9 * 0x3ec];
    sVar2 = *psVar8;
    (&DAT_83cc66ce)[uVar9 * 0x3ec] = sVar1 + (*(ushort *)(native_locals+8));
    *psVar8 = sVar2 + (*(ushort (*)[3])(native_locals+10))[0];
    game_83c2c240(sVar1 + (*(ushort *)(native_locals+8)),sVar2 + (*(ushort (*)[3])(native_locals+10))[0],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
    if (((*(ushort *)(native_locals+4)) != (*(ushort *)(native_locals+0))) || ((*(ushort *)(native_locals+6)) != (*(ushort *)(native_locals+2)))) {
      game_83c2da90((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),0,'\x01');
    }
  }
  if (((*(ushort *)(native_locals+0)) != (*(ushort *)(native_locals+4))) || ((*(ushort *)(native_locals+6)) != (*(ushort *)(native_locals+2)))) {
    iVar6 = uVar9 * 0x7d8;
    game_83c2dc40((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)));
    game_83c21d20(*(short *)(&UNK_83cc66cc + iVar6));
    uVar9 = game_83c2dd50((&DAT_83cc66d2)[uVar9 * 0x3ec]);
    iVar5 = game_83c23ca0('\x02',(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),uVar9,(uint)(&DAT_83cc66a8 + iVar6));
    *(short *)(&UNK_83cc66cc + iVar6) = (short)iVar5;
    game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
  }
  return 1;
}
