#include "recovered.h"

uint game_83c16088(short param_1,short param_2,uint param_3,ushort param_4,uchar param_5,uint param_6
                 ,uchar param_7,uchar param_8,char param_9,uint param_10)

{
  _Alignas(16) byte native_locals[80];
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;



  (*(int *)(native_locals+16)) = (int)param_1;
  game_83c510ac((*(uchar (*)[16])(native_locals+0)),'\0',10);
  (*h1_gui->api_880)(param_3,(uint)(*(uchar (*)[16])(native_locals+0)),10);
  uVar2 = game_83c50d94((char *)(*(uchar (*)[16])(native_locals+0)));
  if (param_9 != '\0') {
    uVar2 = (uint)param_7;
  }
  uVar2 = uVar2 << 0x18;
  iVar5 = (int)uVar2 >> 0x18;
  iVar4 = 1;
  if (0 < iVar5) {
    iVar3 = (uint)param_8 * 8;
    do {
      sVar1 = *(short *)(&DAT_83c6ab1e + iVar3);
      resource_draw((uint)param_4,
                   (short)(*(int *)(native_locals+16)) + ((ushort)param_7 - (short)iVar4) * (ushort)param_5,param_2,
                   *(short *)(&DAT_83c6ab1c + iVar3),sVar1,0,
                   (short)((((int)param_3 % 10) * (int)sVar1 + (uint)param_8 * (int)sVar1 * 10) *
                           0x10000 >> 0x10),param_10,0);
      iVar4 = (iVar4 + 1) * 0x1000000 >> 0x18;
      uVar2 = 0x66660000;
      param_3 = (int)param_3 / 10;
    } while (iVar4 <= iVar5);
  }
  return uVar2;
}
