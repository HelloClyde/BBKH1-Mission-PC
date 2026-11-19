#include "recovered.h"

uint game_83c07690(int param_1)

{
  uint uVar1;
  uint uVar2;

  *(undefined2 *)(param_1 + 0x38) = 1;
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined4 *)(param_1 + 0x40) = 0;
  game_83c37b40(0x62,'\x02',0);
  uVar1 = 3;
  uVar2 = 0;
  *(undefined2 *)(param_1 + 0x3a) = 1;
  game_83c37b40(0x62,'\x03',0);
  *(undefined1 *)(param_1 + 0x80) = 0;
  *(undefined1 *)(param_1 + 0x81) = 0;
  *(undefined1 *)(param_1 + 0x82) = 0;
  *(undefined2 *)(param_1 + 0x72) = 0;
  *(undefined2 *)(param_1 + 0x74) = 0;
  *(undefined2 *)(param_1 + 0x76) = 0;
  game_83c06d10(param_1);
  game_83c001a0(param_1);
  game_83c06d38(param_1);
  game_83c06eb8(param_1);
  game_83c06ee0(param_1);
  game_83c06eec(param_1);
  game_83c06ef8(param_1);
  game_83c06f18(param_1,uVar1,uVar2);
  game_83c06ff8(param_1,uVar1,uVar2);
  game_83c070d8(param_1);
  game_83c070f8(param_1);
  game_83c071a4(param_1);
  game_83c071cc(param_1);
  *(undefined1 *)(param_1 + 0x7f) = 1;
  *(undefined1 *)(param_1 + 0x7b) = 1;
  *(undefined1 *)(param_1 + 0x7c) = 1;
  *(undefined1 *)(param_1 + 0x7d) = 1;
  *(undefined1 *)(param_1 + 0x7e) = 1;
  *(ushort *)(param_1 + 0x5a) = *(ushort *)(param_1 + 0x6c);
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(param_1 + 0x6e);
  *(undefined2 *)(param_1 + 0x5e) = *(undefined2 *)(param_1 + 0x70);
  *(undefined1 *)(param_1 + 0x7a) = 0;
  return (uint)*(ushort *)(param_1 + 0x6c);
}
