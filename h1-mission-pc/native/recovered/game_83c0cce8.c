#include "recovered.h"

uint game_83c0cce8(uint param_1,char param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;

  uVar5 = param_1 & 0xffff;
  iVar4 = uVar5 * 0x1a8;
  if (((((&DAT_83caa9e5)[iVar4] & 4) == 0) && (*(ushort *)(&DAT_83caa9c0 + iVar4) / 0x14 < 7)) &&
     ((int)(uint)(byte)(&DAT_83caa9e0)[iVar4] < (int)(6 - *(ushort *)(&DAT_83caa9c0 + iVar4) / 0x14)
     )) {
    uVar5 = 1;
    (&DAT_83caa9e0)[iVar4] = (&DAT_83caa9e0)[iVar4] + 1;
  }
  else {
    iVar4 = uVar5 * 0x1a8;
    if (((&DAT_83caa9e5)[iVar4] & 4) == 0) {
      (&DAT_83caa9e5)[iVar4] = 4;
      (&DAT_83caa9dd)[iVar4] = 4;
      (&DAT_83caa9e4)[iVar4] = 1;
      (&DAT_83caa9e9)[iVar4] = 1;
    }
    if ((&DAT_83caa9e4)[iVar4] == '\0') {
      (&DAT_83caa9e9)[iVar4] = 1;
      cVar1 = (&DAT_83caa9dd)[iVar4] + '\x01';
      (&DAT_83caa9dd)[iVar4] = cVar1;
      (&DAT_83caa9e4)[iVar4] = 1;
      if (cVar1 == '\x06') {
        uVar2 = game_83c0d1f0(uVar5);
        if (uVar2 == 0xff) {
          if (param_2 == '\x03') {
            (&DAT_83caa9e9)[iVar4] = 1;
            DAT_83cc66cb = 10;
            (&DAT_83caa9e1)[iVar4] = 2;
            (&DAT_83caa9dd)[iVar4] = 0;
            DAT_83cc66b1 = 1;
            DAT_83cc66ca = 1;
            DAT_83cc66a9 = 0;
          }
          else if (param_2 == '\a') {
            (&DAT_83caa9e9)[iVar4] = 1;
            DAT_83cc66cb = 10;
            (&DAT_83caa9e1)[iVar4] = 7;
            (&DAT_83caa9dd)[iVar4] = 0;
            DAT_83cc66b1 = 1;
            DAT_83cc66ca = 1;
            DAT_83cc66a9 = 0;
          }
          uVar5 = 0;
        }
        else {
          iVar4 = uVar2 * 0x7d8;
          if (((((&DAT_83cc66ca)[iVar4] & 0xc) == 0) &&
              (uVar3 = game_83c67e00(), (int)uVar3 % 100 < 0x1e)) &&
             (((&DAT_83cc66ca)[iVar4] & 0x10) == 0)) {
            (&DAT_83cc66cb)[iVar4] = 1;
            (&DAT_83cc66ca)[iVar4] = 0x10;
            (&DAT_83cc66a9)[iVar4] = 0x13;
            (&DAT_83cc66b1)[iVar4] = 1;
          }
          (&DAT_83caa9e0)[uVar5 * 0x1a8] = 1;
          game_83c0d060((uint)(&DAT_83caa9b0 + uVar5 * 0xd4),(uint)(&DAT_83cc6620 + uVar2 * 0x3ec),
                       '\0');
          uVar5 = 1;
        }
      }
      else {
        if ('\x06' < cVar1) {
          (&DAT_83caa9e5)[iVar4] = 2;
          (&DAT_83caa9e9)[iVar4] = 1;
          (&DAT_83caa9d2)[iVar4] = 0;
          (&DAT_83caa9dd)[iVar4] = 0;
          if ((param_2 == '\x03') || (param_2 == '\a')) {
            (&DAT_83caa9e1)[iVar4] = param_2;
          }
        }
        uVar5 = 1;
      }
    }
    else {
      uVar5 = 0;
      (&DAT_83caa9e4)[iVar4] = (&DAT_83caa9e4)[iVar4] + -1;
    }
  }
  return uVar5;
}
