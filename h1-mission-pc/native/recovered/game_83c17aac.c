#include "recovered.h"

uint game_83c17aac(void)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;

  if (DAT_83c793eb != '\0') {
    bVar1 = 199 < DAT_83c79232;
    DAT_83c79232 = DAT_83c79232 + 1;
    if (bVar1) {
      DAT_83c79232 = 1;
      game_83c11af0();
    }
    if (99 < DAT_83cc66b2) {
      DAT_83cc66b2 = 0;
      game_83c0e1cc();
    }
  }
  uVar2 = game_83c09768();
  if (DAT_83cc66bc == '\0') {
    uVar3 = game_83c2ec10();
    uVar2 = uVar2 | uVar3;
  }
  else {
    game_83c2f7b4();
  }
  uVar3 = game_83c0ad44();
  uVar4 = game_83c0bac0();
  uVar5 = game_83c0abb0();
  uVar6 = game_83c26af8();
  uVar7 = game_83c0c848();
  uVar7 = uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7;
  game_83c50c2c();
  game_83c17bd8();
  if (DAT_83c79488 == 1) {
    DAT_83c79488 = 0;
    game_83c07e84(-0x7c3399e0);
    uVar7 = 1;
  }
  return uVar7;
}
