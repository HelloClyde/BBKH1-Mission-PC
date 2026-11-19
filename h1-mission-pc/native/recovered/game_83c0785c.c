#include "recovered.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint game_83c0785c(int param_1)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  uint uVar4;

  resource_draw_blended((uint)DAT_83c7944c,DAT_83c6aaac,DAT_83c6aaae,DAT_83c6aab0,DAT_83c6aab2,0,0,
               DAT_83c7949c,1,0x46);
  resource_draw_blended((uint)DAT_83c79462,DAT_83c6aacc,DAT_83c6aace,DAT_83c6aad0,DAT_83c6aad2,0,0,
               DAT_83c7949c,1,100);
  uVar4 = (uint)*(ushort *)(param_1 + 0x6c);
  if (uVar4 == 0) {
    trap(7);
  }
  resource_draw_blended((uint)DAT_83c79444,DAT_83c6aab4,DAT_83c6aab6,DAT_83c6aab8,
               (short)((int)((uVar4 - *(ushort *)(param_1 + 0x5a)) * (int)DAT_83c6aaba) / (int)uVar4
                      ),0,0,DAT_83c7949c,1,0x46);
  uVar4 = (uint)*(ushort *)(param_1 + 0x6e);
  if (uVar4 == 0) {
    trap(7);
  }
  resource_draw_blended((uint)DAT_83c79444,DAT_83c6aabc,DAT_83c6aabe,DAT_83c6aac0,
               (short)((int)((uVar4 - *(ushort *)(param_1 + 0x5c)) * (int)DAT_83c6aac2) / (int)uVar4
                      ),0,0,DAT_83c7949c,1,0x46);
  if (*(uint *)(param_1 + 0x44) == 0) {
    trap(7);
  }
  resource_draw((uint)DAT_83c79420,DAT_83c6aac4,DAT_83c6aac6,
               (short)((uint)(*(int *)(param_1 + 0x40) * (int)DAT_83c6aac8) /
                      *(uint *)(param_1 + 0x44)),DAT_83c6aaca,0,0,DAT_83c7949c,0);
  resource_draw((uint)DAT_83c7940a,DAT_83c6ab18,DAT_83c6ab1a,_DAT_83c6ab1c,_DAT_83c6ab1e,0,
               (short)((*(ushort *)(param_1 + 0x38) / 10) * 0xc0000 >> 0x10),DAT_83c7949c,0);
  resource_draw((uint)DAT_83c7940a,DAT_83c6ab20,DAT_83c6ab22,_DAT_83c6ab24,_DAT_83c6ab1e,0,
               (short)(((uint)*(ushort *)(param_1 + 0x38) % 10) * 0xc0000 >> 0x10),DAT_83c7949c,0);
  if (DAT_83c79490 != 0) {
    resource_draw((uint)DAT_83c793aa,DAT_83c6ab28,DAT_83c6ab2a,0x20,0x20,0,0,DAT_83c7949c,1);
  }
  if (DAT_83c79492 == 0) {
    bVar1 = *(byte *)(param_1 + 0x81);
  }
  else {
    resource_draw((uint)DAT_83c79468,DAT_83c6ab2c,DAT_83c6ab2e,0x20,0x20,0,0,DAT_83c7949c,1);
    bVar1 = *(byte *)(param_1 + 0x81);
  }
  iVar3 = (uint)bVar1 * 0x48 + param_1;
  if ((*(short *)(iVar3 + 0x204) == 0) ||
     (resource_draw((uint)*(ushort *)(iVar3 + 0x220),DAT_83c6ab30,DAT_83c6ab32,0x18,0x18,0,0,
                   DAT_83c7949c,1),
     *(short *)((uint)*(byte *)(param_1 + 0x81) * 0x48 + param_1 + 0x206) == 0)) {
    sVar2 = *(short *)(param_1 + 0x72);
  }
  else {
    resource_draw((uint)DAT_83c7941e,DAT_83c6ab30,DAT_83c6ab32,0x18,0x18,0,0,DAT_83c7949c,1);
    sVar2 = *(short *)(param_1 + 0x72);
  }
  if ((sVar2 != 0) || (*(int *)(param_1 + 0x74) != 0)) {
    resource_draw((uint)DAT_83c793ec,DAT_83c6abb8,DAT_83c6abba,0x18,0x18,0,0x18,DAT_83c7949c,1);
  }
  if (DAT_83c79470 == 1) {
    resource_draw((uint)DAT_83c793ec,DAT_83c6abb8,DAT_83c6abba + -0x1c,0x18,0x18,0,0,DAT_83c7949c,1);
  }
  if (DAT_83c793b0 == 1) {
    ui_draw_tooltip((int)DAT_83c793fc,(int)DAT_83c793a6,(int)DAT_83c79456,0x20,0x83c7e7b0,DAT_83c7949c)
    ;
    DAT_83c79452 = DAT_83c79452 + 1;
    if (DAT_83c79452 == 500) {
      DAT_83c79452 = 0;
      DAT_83c793b0 = 0;
    }
  }
  uVar4 = 1;
  if (DAT_83c79404 == 1) {
    game_83c50ac8();
    uVar4 = resource_draw((uint)DAT_83c7948c,DAT_83c6aaf0,DAT_83c6aaf2,0x1a,0x12,0,0,DAT_83c7949c,1);
  }
  return uVar4;
}
