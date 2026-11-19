#include "recovered.h"

uint game_83c0b608(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  char cVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  int iVar5;
  int iVar6;







  iVar6 = (param_1 & 0xffff) * 0x5c;
  if (((&DAT_83cdc925)[iVar6] & 2) == 0) {
    (&DAT_83cdc925)[iVar6] = 2;
    (&DAT_83cdc921)[iVar6] = 3;
  }
  cVar1 = (&DAT_83cdc921)[iVar6];
  (&DAT_83cdc921)[iVar6] = cVar1 + '\x01';
  if ('\n' < (char)(cVar1 + '\x01')) {
    (&DAT_83cdc921)[iVar6] = 3;
  }
  uVar4 = game_83c0f1d4((&DAT_83cdc920)[iVar6],*(short *)(&DAT_83cdc92a + iVar6),
                       *(short *)(&DAT_83cdc92c + iVar6));
  if (uVar4 == 0) {
    uVar4 = 0;
    (&DAT_83cdc922)[iVar6] = 0;
  }
  else {
    if (uVar4 == 1) {
      game_83c2d0a0((&DAT_83cdc920)[iVar6],&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    }
    else {
      game_83c2d138((&DAT_83cdc920)[iVar6],&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)),(char)uVar4 + -1);
    }
    iVar6 = (param_1 & 0xffff) * 0x5c;
    game_83c2c240(*(short *)(&DAT_83cdc92a + iVar6),*(short *)(&DAT_83cdc92c + iVar6),&(*(ushort *)(native_locals+4)),
                 &(*(ushort *)(native_locals+6)));
    sVar2 = *(short *)(&DAT_83cdc92a + iVar6);
    sVar3 = *(short *)(&DAT_83cdc92c + iVar6);
    *(ushort *)(&DAT_83cdc92a + iVar6) = sVar2 + (*(ushort *)(native_locals+8));
    *(ushort *)(&DAT_83cdc92c + iVar6) = sVar3 + (*(ushort (*)[3])(native_locals+10))[0];
    game_83c2c240(sVar2 + (*(ushort *)(native_locals+8)),sVar3 + (*(ushort (*)[3])(native_locals+10))[0],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
    if (((*(ushort *)(native_locals+4)) == (*(ushort *)(native_locals+0))) && ((*(ushort *)(native_locals+6)) == (*(ushort *)(native_locals+2)))) {
      uVar4 = 1;
    }
    else {
      game_83c2dc40((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)));
      game_83c21d20(*(short *)(&UNK_83cdc928 + iVar6));
      uVar4 = game_83c2dd50(*(short *)(&DAT_83cdc92e + iVar6));
      iVar5 = game_83c23ca0('\x05',(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),uVar4,(uint)(&UNK_83cdc914 + iVar6));
      *(short *)(&UNK_83cdc928 + iVar6) = (short)iVar5;
      game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
      uVar4 = 1;
    }
  }
  return uVar4;
}
