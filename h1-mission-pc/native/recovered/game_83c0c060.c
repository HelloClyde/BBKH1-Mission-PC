#include "recovered.h"

uint game_83c0c060(uint param_1,int param_2)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;

  uVar6 = 0;
  iVar3 = 0;
  do {
    sVar1 = *(short *)(iVar3 + param_2 + 0x170);
    if (sVar1 != 0) {
      uVar4 = 1;
      uVar5 = 4;
      while (sVar1 != *(short *)((int)&DAT_83c795a0 + uVar5)) {
        uVar4 = uVar4 + 1 & 0xff;
        uVar5 = uVar4 << 2;
        if (0x31 < uVar4) {
          return uVar5;
        }
      }
      if (0x31 < uVar4) {
        return 0;
      }
      uVar2 = (&DAT_83c795a2)[uVar4 * 2];
      uVar5 = (*h1_gui->api_88c)();
      iVar3 = game_83c67de0((int)uVar5 % 100);
      if (iVar3 < (int)(uint)uVar2) {
        uVar5 = game_83c1d154((uint)(&DAT_83c795a0)[uVar4 * 2]);
        game_83c493a0((ushort)uVar5);
        uVar4 = game_83c1dff4(uVar5);
        if (uVar4 != 0) {
          game_83c3c4e0((ushort)uVar5,uVar4,0,&DAT_83c793c6);
        }
      }
    }
    uVar6 = uVar6 + 1 & 0xff;
    iVar3 = uVar6 << 1;
    if (2 < uVar6) {
      uVar5 = (uint)DAT_83c795a2;
      uVar6 = (*h1_gui->api_88c)();
      iVar3 = game_83c67de0((int)uVar6 % 100);
      uVar6 = 0;
      if ((iVar3 < (int)uVar5) && (uVar6 = 0, DAT_83c795a0 != 0)) {
        uVar6 = (*h1_gui->api_88c)();
        if (DAT_83c795a0 == 0) {
          trap(7);
        }
        uVar6 = game_83c67de0((int)uVar6 % (int)(uint)DAT_83c795a0);
        if ((uVar6 & 0xffff) != 0) {
          game_83c3c3a8(0x2712);
          iVar3 = DAT_83cc6624 + (uVar6 & 0xffff);
          uVar6 = (uint)(999999999 < iVar3);
          DAT_83cc6624 = 999999999;
          if (uVar6 == 0) {
            DAT_83cc6624 = iVar3;
          }
        }
      }
      return uVar6;
    }
  } while( true );
}
