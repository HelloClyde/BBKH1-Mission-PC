#include "recovered.h"

uint game_83c4b47c(int param_1,ushort param_2,ushort *param_3,uchar param_4)

{
  byte bVar1;
  uint uVar2;
  int in_t2;

  bVar1 = *(byte *)((int)param_3 + 5);
  if (bVar1 == 2) {
    bVar1 = (byte)param_3[3];
    if (bVar1 == 2) {
      in_t2 = 0x96;
    }
    else if (bVar1 < 3) {
      if (bVar1 == 1) {
        in_t2 = 200;
      }
    }
    else if (bVar1 == 3) {
      in_t2 = 100;
    }
    if ((int)(uint)*(ushort *)(param_1 + 0x6e) < (int)((uint)*(ushort *)(param_1 + 0x5c) + in_t2)) {
      *(ushort *)(param_1 + 0x5c) = *(ushort *)(param_1 + 0x6e);
    }
    else {
      *(ushort *)(param_1 + 0x5c) = (short)in_t2 + *(ushort *)(param_1 + 0x5c);
    }
    goto LAB_83c4b4b8;
  }
  if (bVar1 < 3) {
    if (bVar1 == 1) {
      bVar1 = (byte)param_3[3];
      if (bVar1 == 2) {
        in_t2 = 0xfa;
      }
      else if (bVar1 < 3) {
        if (bVar1 == 1) {
          in_t2 = 400;
        }
      }
      else if (bVar1 == 3) {
        in_t2 = 0x96;
      }
      if ((int)(uint)*(ushort *)(param_1 + 0x6c) < (int)((uint)*(ushort *)(param_1 + 0x5a) + in_t2))
      {
        *(ushort *)(param_1 + 0x5a) = *(ushort *)(param_1 + 0x6c);
      }
      else {
        *(ushort *)(param_1 + 0x5a) = (short)in_t2 + *(ushort *)(param_1 + 0x5a);
      }
    }
    goto LAB_83c4b4b8;
  }
  if (bVar1 != 3) goto LAB_83c4b4b8;
  bVar1 = (byte)param_3[3];
  if (bVar1 == 2) {
LAB_83c4b5b8:
    in_t2 = 0;
  }
  else if (bVar1 < 3) {
    if (bVar1 == 1) goto LAB_83c4b5b8;
  }
  else if (bVar1 == 3) {
    in_t2 = 0;
  }
  if ((int)(uint)*(ushort *)(param_1 + 0x70) < (int)((uint)*(ushort *)(param_1 + 0x5e) + in_t2)) {
    *(ushort *)(param_1 + 0x5e) = *(ushort *)(param_1 + 0x70);
  }
  else {
    *(ushort *)(param_1 + 0x5e) = (short)in_t2 + *(ushort *)(param_1 + 0x5e);
  }
LAB_83c4b4b8:
  uVar2 = game_83c4ad94(param_1,param_2,*param_3,(uint)param_4,1);
  game_83c07e84(-0x7c3399e0);
  DAT_83c79488 = 1;
  return uVar2;
}
