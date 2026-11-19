#include "recovered.h"

uint game_83c15970(void)

{
  _Alignas(16) byte native_locals[64];
  uchar *puVar1;
  uchar *argument0;
  uint uVar2;
  uchar *puVar3;
  uchar *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;






  argument0 = (uchar *)(*h1_gui->api_860)(0x5fa36);
  if (argument0 == (uchar *)0x0) {
    uVar2 = game_83c13910(0x83c6a6bc,0x32,0);
  }
  else {
    uVar2 = (*h1_gui->api_8f4)((uint)(*(undefined1 (*)[2])(native_locals+16)),0);
    if (uVar2 != 0) {
      game_83c510d4(argument0,&DAT_83c6b824,0x36);
      iVar6 = (int)(((*(ushort *)(native_locals+20)) - 1) * 0x10000) >> 0x10;
      iVar7 = ((short)(*(ushort *)(native_locals+20)) + -1) * (int)(*(short *)(native_locals+22));
      iVar8 = 0;
      if (-1 < iVar6) {
        do {
          iVar5 = 0;
          if (0 < (int)((uint)(*(ushort *)(native_locals+18)) << 0x10)) {
            puVar4 = (uchar *)(iVar7 + uVar2);
            puVar3 = argument0 + iVar8 + 0x36;
            do {
              *puVar3 = *puVar4;
              iVar5 = (iVar5 + 1) * 0x10000 >> 0x10;
              puVar3[1] = puVar4[1];
              puVar1 = puVar4 + 2;
              puVar4 = puVar4 + 4;
              puVar3[2] = *puVar1;
              puVar3 = puVar3 + 3;
            } while (iVar5 < (short)(*(ushort *)(native_locals+18)));
          }
          iVar6 = (iVar6 + -1) * 0x10000 >> 0x10;
          iVar7 = iVar7 - (*(short *)(native_locals+22));
          iVar8 = iVar8 + 0x5a0;
        } while (-1 < iVar6);
      }
      puVar3 = (uchar *)(*h1_gui->api_860)(0xff);
      if (puVar3 != (uchar *)0x0) {
        game_83c51088((char *)puVar3,&DAT_83c6a690);
        (*h1_gui->api_880)((uint)DAT_83c793a4,(uint)(*(char (*)[16])(native_locals+0)),10);
        game_83c676b0((char *)puVar3,(*(char (*)[16])(native_locals+0)));
        game_83c676b0((char *)puVar3,&DAT_83c6a6b0);
        DAT_83c793a4 = DAT_83c793a4 + 1;
        if (DAT_83c793a4 == -1) {
          DAT_83c793a4 = 0;
        }
        uVar2 = (*h1_gui->api_934)((uint)puVar3,0x83c6a6b8);
        if (uVar2 == 0) {
          (*h1_gui->api_864)((uint)argument0);
          argument0 = puVar3;
        }
        else {
          (*h1_gui->api_94c)((uint)argument0,0x5fa36,1,uVar2);
          (*h1_gui->api_924)(uVar2);
          (*h1_gui->api_864)((uint)puVar3);
        }
      }
    }
    uVar2 = (*h1_gui->api_864)((uint)argument0);
  }
  return uVar2;
}
