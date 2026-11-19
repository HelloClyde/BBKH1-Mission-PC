#include "recovered.h"

uint game_83c0b458(uint param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;

  iVar3 = (param_1 & 0xffff) * 0x5c;
  uVar1 = game_83c2dd50(*(short *)(&DAT_83cdc92e + iVar3));
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar2 = game_83c1cfe0((uint)*(ushort *)(uVar1 + 8),(uint)*(ushort *)(uVar1 + 4),
                         (uint)*(ushort *)(uVar1 + 6),1);
    if (3 < (uVar2 & 0xff) >> 3) {
      if (*(short *)(&DAT_83cdc926 + iVar3) == 0) {
        (&DAT_83cdc924)[iVar3] = 5;
        return 5;
      }
      *(short *)(&DAT_83cdc926 + iVar3) = *(short *)(&DAT_83cdc926 + iVar3) + -1;
    }
    iVar3 = (param_1 & 0xffff) * 0x5c;
    if (((&DAT_83cdc925)[iVar3] & 1) == 0) {
      (&DAT_83cdc925)[iVar3] = 1;
      *(undefined2 *)(&DAT_83cdc936 + iVar3) = 10;
      DAT_83c79211 = '\x01';
      (&DAT_83cdc921)[iVar3] = 0;
    }
    if (*(ushort *)(&DAT_83cdc936 + iVar3) == 0) {
      if (DAT_83c79211 == '\x01') {
        if ('\x01' < (char)(&DAT_83cdc921)[iVar3]) {
          DAT_83c79211 = 2;
          return 2;
        }
        uVar2 = (byte)(&DAT_83cdc921)[iVar3] + 1;
      }
      else {
        if ((char)(&DAT_83cdc921)[iVar3] < 1) {
          DAT_83c79211 = 1;
          return (int)(char)(&DAT_83cdc921)[iVar3];
        }
        uVar2 = (byte)(&DAT_83cdc921)[iVar3] - 1;
      }
      (&DAT_83cdc921)[iVar3] = (char)uVar2;
      *(undefined2 *)(&DAT_83cdc936 + iVar3) = 10;
    }
    else {
      uVar2 = *(ushort *)(&DAT_83cdc936 + iVar3) - 1;
      *(short *)(&DAT_83cdc936 + iVar3) = (short)uVar2;
    }
  }
  return uVar2;
}
