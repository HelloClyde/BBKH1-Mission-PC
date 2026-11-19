#include "recovered.h"

uint game_83c3afcc(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[128];
  byte bVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;



  iVar2 = *param_2;
  *param_2 = iVar2 + 1;
  game_83c510d4((*(byte (*)[8])(native_locals+0)),(uchar *)(param_1 + iVar2 + 1),2);
  pcVar4 = (char *)(param_1 + *param_2 + 2);
  *param_2 = *param_2 + 2;
  iVar2 = game_83c50d94(pcVar4);
  *param_2 = *param_2 + iVar2 + 1;
  game_83c510ac((uchar *)(*(ushort (*)[40])(native_locals+8)),'\0',0x50);
  game_83c13578(pcVar4,(int)(*(ushort (*)[40])(native_locals+8)));
  if (0x14 < (*(byte (*)[8])(native_locals+0))[0]) {
    (*(byte (*)[8])(native_locals+0))[0] = 0x14;
  }
  uVar3 = (uint)((*(byte (*)[8])(native_locals+0))[0] < 3);
  uVar6 = 1;
  if (uVar3 == 0) {
    if ((*(byte (*)[8])(native_locals+0))[0] == 0) {
      return 0;
    }
    uVar3 = game_83c67e00();
    iVar2 = game_83c67de0((int)uVar3 % 3);
    uVar3 = iVar2 + 1;
    uVar6 = uVar3 & 0xff;
  }
  uVar5 = 0;
  if (uVar6 != 0) {
    bVar1 = 0;
LAB_83c3b0f0:
    do {
      uVar3 = game_83c67e00();
      if ((*(byte (*)[8])(native_locals+0))[0] == 0) {
        trap(7);
      }
      uVar3 = game_83c67de0((int)uVar3 % (int)(uint)(*(byte (*)[8])(native_locals+0))[0]);
      uVar3 = uVar3 & 0xff;
      bVar1 = bVar1 + 1;
      if (*(int *)((*(ushort (*)[40])(native_locals+8)) + uVar3 * 2) == 0) {
        if (bVar1 < 200) goto LAB_83c3b0f0;
      }
      else {
        game_83c493a0((*(ushort (*)[40])(native_locals+8))[uVar3 * 2]);
        ((*(ushort (*)[40])(native_locals+8)) + uVar3 * 2)[0] = 0;
        ((*(ushort (*)[40])(native_locals+8)) + uVar3 * 2)[1] = 0;
      }
      uVar3 = uVar5 + 1;
      uVar5 = uVar3 & 0xff;
      bVar1 = 0;
    } while (uVar5 < uVar6);
  }
  return uVar3;
}
