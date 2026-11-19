#include "recovered.h"

uint game_83c186dc(uint *param_1)

{
  H1GuiApi *pHVar1;
  H1GuiApi_858 *pHVar2;
  uint uVar3;

  pHVar1 = h1_gui;
  uVar3 = 0;
  if (((int)DAT_83c6ac2c < (int)DAT_83c79414) &&
     ((int)DAT_83c79414 < (int)DAT_83c6ac2c + (int)DAT_83c6ac30)) {
    if (((int)DAT_83c6ac2e < (int)DAT_83c793cc) &&
       (((int)DAT_83c793cc < (int)DAT_83c6ac2e + (int)DAT_83c6ac32 && (DAT_83c79404 == 1)))) {
      uVar3 = (uint)DAT_83cc1042;
      *param_1 = 0x10;
      pHVar2 = pHVar1->api_858;
      param_1[1] = uVar3;
      (*pHVar2)(0x10,uVar3,param_1[2]);
      uVar3 = 1;
    }
  }
  return uVar3;
}
