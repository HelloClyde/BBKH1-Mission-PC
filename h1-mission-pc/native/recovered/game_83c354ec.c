#include "recovered.h"

uint game_83c354ec(short param_1,uchar param_2,short param_3,short param_4,uint param_5)

{
  _Alignas(16) byte native_locals[56];
  uint uVar1;
  int iVar2;
  uint uVar3;



  uVar3 = 0;
  uVar1 = 0;
  while ((&DAT_83cdc910)[uVar3 * 0xe + uVar1 * 0x10] != param_1) {
    uVar3 = uVar3 + 1 & 0xff;
    uVar1 = uVar3 << 1;
    if (0x13 < uVar3) {
      return uVar1;
    }
  }
  if (0x13 < uVar3) {
    return 0;
  }
  iVar2 = uVar3 * 0x5c;
  game_83c2c240(*(short *)(&DAT_83cdc92a + iVar2),*(short *)(&DAT_83cdc92c + iVar2),&(*(ushort *)(native_locals+0)),
               (*(ushort (*)[3])(native_locals+2)));
  (&DAT_83cdc920)[iVar2] = param_2;
  switch(param_2) {
  case '\0':
  case '\x04':
    iVar2 = (int)param_4 - (int)(short)(*(ushort (*)[3])(native_locals+2))[0];
    break;
  case '\x01':
  case '\x02':
  case '\x03':
  case '\x05':
  case '\x06':
  case '\a':
    iVar2 = (int)param_3 - (int)(short)(*(ushort *)(native_locals+0));
    break;
  default:
    goto switchD_83c355fc_default;
  }
  iVar2 = game_83c67de0(iVar2);
  (&DAT_83cdc922)[uVar3 * 0x5c] = (char)(iVar2 << 2);
switchD_83c355fc_default:
  iVar2 = uVar3 * 0x5c;
  if ((&DAT_83cdc922)[iVar2] == '\0') {
    return (uint)(&UNK_83cdc918 + iVar2);
  }
  do {
    game_83c0b608(uVar3);
    game_83c2e9f0();
    game_83c13760(param_5);
    uVar1 = (byte)(&DAT_83cdc922)[iVar2] - 1;
    (&DAT_83cdc922)[iVar2] = (char)uVar1;
  } while ((uVar1 & 0xff) != 0);
  return uVar1;
}
