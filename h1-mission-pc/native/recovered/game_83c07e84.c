#include "recovered.h"

uint game_83c07e84(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;

  uVar1 = game_83c50984(param_1,1);
  iVar3 = param_1 + 0xb8;
  uVar2 = game_83c410c0(iVar3,uVar1,'\x02','\x01','\x01');
  if (uVar2 == 0xffff) {
    uVar2 = game_83c410c0(iVar3,uVar1,'\x02','\x01','\x02');
    if (uVar2 == 0xffff) {
      uVar2 = game_83c410c0(iVar3,uVar1,'\x02','\x01','\x03');
      if (uVar2 == 0xffff) {
        DAT_83c79490 = 0;
      }
      else {
        DAT_83c79490 = *(ushort *)(uVar2 * 4 + param_1 + 0xba);
        uVar2 = game_83c1dff4((uint)DAT_83c79490);
        DAT_83c793aa = *(undefined2 *)(uVar2 + 0x12);
      }
    }
    else {
      DAT_83c79490 = *(ushort *)(uVar2 * 4 + param_1 + 0xba);
      uVar2 = game_83c1dff4((uint)DAT_83c79490);
      DAT_83c793aa = *(undefined2 *)(uVar2 + 0x12);
    }
  }
  else {
    DAT_83c79490 = *(ushort *)(uVar2 * 4 + param_1 + 0xba);
    uVar2 = game_83c1dff4((uint)DAT_83c79490);
    DAT_83c793aa = *(undefined2 *)(uVar2 + 0x12);
  }
  uVar2 = game_83c410c0(iVar3,uVar1,'\x02','\x02','\x01');
  if (uVar2 == 0xffff) {
    uVar2 = game_83c410c0(iVar3,uVar1,'\x02','\x02','\x02');
    if (uVar2 == 0xffff) {
      uVar1 = game_83c410c0(iVar3,uVar1,'\x02','\x02','\x03');
      if (uVar1 == 0xffff) {
        DAT_83c79492 = 0;
        return 0x3fffc;
      }
      DAT_83c79492 = *(ushort *)(uVar1 * 4 + param_1 + 0xba);
      uVar1 = game_83c1dff4((uint)DAT_83c79492);
      DAT_83c79468 = *(ushort *)(uVar1 + 0x12);
    }
    else {
      DAT_83c79492 = *(ushort *)(uVar2 * 4 + param_1 + 0xba);
      uVar1 = game_83c1dff4((uint)DAT_83c79492);
      DAT_83c79468 = *(ushort *)(uVar1 + 0x12);
    }
  }
  else {
    DAT_83c79492 = *(ushort *)(uVar2 * 4 + param_1 + 0xba);
    uVar1 = game_83c1dff4((uint)DAT_83c79492);
    DAT_83c79468 = *(ushort *)(uVar1 + 0x12);
  }
  return (uint)DAT_83c79468;
}
