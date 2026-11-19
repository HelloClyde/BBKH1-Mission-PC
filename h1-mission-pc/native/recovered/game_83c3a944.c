#include "recovered.h"

uint game_83c3a944(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[224];
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;


  pcVar6 = (char *)(param_1 + *param_2 + 1);
  *param_2 = *param_2 + 1;
  iVar1 = game_83c50d94(pcVar6);
  *param_2 = *param_2 + iVar1 + 1;
  game_83c510ac((uchar *)(*(ushort (*)[96])(native_locals+0)),'\0',0xc0);
  game_83c13578(pcVar6,(int)(*(ushort (*)[96])(native_locals+0)));
  game_83c510ac((uchar *)&DAT_83caa7f0,'\0',0x78);
  uVar5 = 0;
  uVar2 = 0;
  do {
    uVar4 = uVar5 >> 2;
    uVar3 = uVar5 & 3;
    uVar5 = uVar5 + 1 & 0xff;
    if (*(ushort *)((int)(*(ushort (*)[96])(native_locals+0)) + uVar2) < 0x3a99) {
      (&DAT_83caa7f0)[uVar4 * 5 + uVar3] = *(ushort *)((int)(*(ushort (*)[96])(native_locals+0)) + uVar2);
    }
    uVar2 = uVar5 << 2;
  } while (uVar5 < 0x30);
  return uVar2;
}
