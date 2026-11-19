#include "recovered.h"

uint game_83c35730(short param_1,uchar param_2,short param_3,short param_4,uint param_5)

{
  _Alignas(16) byte native_locals[56];
  uint uVar1;
  int iVar2;
  uint uVar3;



  uVar3 = 0;
  uVar1 = 0;
  while ((&DAT_83cc6620)[(uVar1 * 4 + uVar3 * -5) * 4] != param_1) {
    uVar3 = uVar3 + 1 & 0xff;
    uVar1 = uVar3 << 6;
    if (4 < uVar3) {
      return uVar1;
    }
  }
  if (4 < uVar3) {
    return 0;
  }
  game_83c2c240((&DAT_83cc66ce)[uVar3 * 0x3ec],(&DAT_83cc66d0)[uVar3 * 0x3ec],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
  (&DAT_83cc66a8)[uVar3 * 0x7d8] = param_2;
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
    goto switchD_83c35840_default;
  }
  iVar2 = game_83c67de0(iVar2);
  (&UNK_83cc66aa)[uVar3 * 0x7d8] = (char)(iVar2 << 2);
switchD_83c35840_default:
  iVar2 = uVar3 * 0x7d8;
  if ((&UNK_83cc66aa)[iVar2] == '\0') {
    return (uint)(&DAT_83cc66a8 + iVar2);
  }
  do {
    game_83c2c5e0(uVar3,(&DAT_83cc66a8)[iVar2]);
    game_83c2ec10();
    game_83c2e9f0();
    game_83c13760(param_5);
    uVar1 = (byte)(&UNK_83cc66aa)[iVar2] - 1;
    (&UNK_83cc66aa)[iVar2] = (char)uVar1;
  } while ((uVar1 & 0xff) != 0);
  return uVar1;
}
