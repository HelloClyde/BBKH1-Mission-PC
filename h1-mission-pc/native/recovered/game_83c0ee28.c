#include "recovered.h"

uint game_83c0ee28(uint param_1)

{
  _Alignas(16) byte native_locals[64];
  char cVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;







  uVar7 = param_1 & 0xffff;
  iVar5 = uVar7 * 0x1a8;
  if (((&DAT_83caaa06)[iVar5] != '\0') && ((&DAT_83caaa31)[iVar5] == '\x01')) {
    (&DAT_83caaa06)[iVar5] = 0;
  }
  if (((&DAT_83caaa06)[uVar7 * 0x1a8] != '\0') && ((&DAT_83caaa31)[uVar7 * 0x1a8] == '\x02')) {
    return 1;
  }
  iVar5 = uVar7 * 0x1a8;
  cVar1 = (&DAT_83caa9dd)[iVar5];
  (&DAT_83caa9e9)[iVar5] = 1;
  (&DAT_83caa9dd)[iVar5] = cVar1 + '\x01';
  if ('\x03' < (char)(cVar1 + '\x01')) {
    (&DAT_83caa9dd)[iVar5] = 0;
  }
  if ((&DAT_83caab2b)[iVar5] == '\0') {
    uVar4 = game_83c0f1d4((&DAT_83caa9dc)[iVar5],(&DAT_83caa9f0)[uVar7 * 0xd4],
                         (&DAT_83caa9f2)[uVar7 * 0xd4]);
    if (uVar4 == 0) {
LAB_83c0f0f4:
      (&DAT_83caa9de)[iVar5] = 0;
      return 0;
    }
    if (uVar4 == 1) {
      game_83c2d0a0((&DAT_83caa9dc)[iVar5],&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    }
    else {
      game_83c2d138((&DAT_83caa9dc)[iVar5],&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)),(char)uVar4 + -1);
    }
  }
  else {
    uVar4 = game_83c0f900(uVar7,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    if (uVar4 == 0) {
      uVar4 = game_83c0f1d4((&DAT_83caa9dc)[iVar5],(&DAT_83caa9f0)[uVar7 * 0xd4],
                           (&DAT_83caa9f2)[uVar7 * 0xd4]);
      if (uVar4 == 0) {
        (&DAT_83caab2b)[iVar5] = 0;
        goto LAB_83c0f0f4;
      }
      if (uVar4 == 1) {
        game_83c2d0a0((&DAT_83caa9dc)[iVar5],&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
      }
      else {
        game_83c2d138((&DAT_83caa9dc)[iVar5],&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)),(char)uVar4 + -1);
      }
      (&DAT_83caab2b)[uVar7 * 0x1a8] = 0;
    }
    else if (uVar4 == 2) {
      (&DAT_83caab2b)[iVar5] = 0;
      (&DAT_83caa9df)[iVar5] = 0;
      return 1;
    }
  }
  game_83c2c240((&DAT_83caa9f0)[uVar7 * 0xd4],(&DAT_83caa9f2)[uVar7 * 0xd4],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
  sVar2 = (&DAT_83caa9f0)[uVar7 * 0xd4];
  sVar3 = (&DAT_83caa9f2)[uVar7 * 0xd4];
  (&DAT_83caa9f2)[uVar7 * 0xd4] = sVar3 + (*(ushort (*)[3])(native_locals+10))[0];
  (&DAT_83caa9f0)[uVar7 * 0xd4] = sVar2 + (*(ushort *)(native_locals+8));
  game_83c2c240(sVar2 + (*(ushort *)(native_locals+8)),sVar3 + (*(ushort (*)[3])(native_locals+10))[0],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  if (((*(ushort *)(native_locals+4)) != (*(ushort *)(native_locals+0))) || ((*(ushort *)(native_locals+6)) != (*(ushort *)(native_locals+2)))) {
    iVar6 = uVar7 * 0x1a8;
    game_83c2dc40((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)));
    game_83c21d20(*(short *)(&DAT_83caa9ee + iVar6));
    uVar7 = game_83c2dd50(*(short *)(&DAT_83caa9f4 + iVar6));
    iVar5 = game_83c23ca0('\x06',(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),uVar7,(uint)(&DAT_83caa9dc + iVar6));
    *(short *)(&DAT_83caa9ee + iVar6) = (short)iVar5;
    game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
  }
  return 1;
}
