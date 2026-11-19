#include "recovered.h"

uint game_83c18300(uint *param_1)

{
  int iVar1;
  H1GuiApi_858 *pHVar2;
  uint uVar3;
  uint uVar4;
  uint argument2;

  uVar4 = 1;
  iVar1 = 4;
  do {
    if (((int)*(short *)(iVar1 + -0x7c39552c) < (int)DAT_83c79414) &&
       ((int)DAT_83c79414 < *(short *)(iVar1 + -0x7c39552c) + 0x1a)) {
      if (((int)*(short *)(iVar1 + -0x7c39552a) < (int)DAT_83c793cc) &&
         ((int)DAT_83c793cc < *(short *)(iVar1 + -0x7c39552a) + 0x12)) {
        switch(uVar4) {
        case 1:
          uVar4 = (uint)DAT_83cc1034;
          goto LAB_83c1858c;
        case 2:
          goto switchD_83c18690_caseD_2;
        case 3:
          goto switchD_83c18690_caseD_3;
        case 4:
          goto switchD_83c18690_caseD_4;
        case 5:
          uVar4 = (uint)DAT_83cc103a;
          goto LAB_83c1858c;
        case 6:
          argument2 = param_1[2];
          pHVar2 = h1_gui->api_858;
          uVar4 = 1;
          uVar3 = 1;
          goto LAB_83c1866c;
        case 7:
          uVar4 = (uint)DAT_83cc1044;
          goto LAB_83c1858c;
        }
        break;
      }
    }
    uVar4 = uVar4 + 1 & 0xff;
    iVar1 = uVar4 << 2;
  } while (uVar4 < 8);
  if (((int)DAT_83c6ac2c < (int)DAT_83c79414) &&
     ((int)DAT_83c79414 < (int)DAT_83c6ac2c + (int)DAT_83c6ac30)) {
    if (((int)DAT_83c793cc <= (int)DAT_83c6ac2e) ||
       ((int)DAT_83c6ac2e + (int)DAT_83c6ac32 <= (int)DAT_83c793cc)) goto LAB_83c1841c;
    if (DAT_83c79404 == 1) {
      return 1;
    }
    goto LAB_83c18408;
  }
LAB_83c1841c:
  if (((int)DAT_83c6ab30 < (int)DAT_83c79414) && ((int)DAT_83c79414 < DAT_83c6ab30 + 0x20)) {
    if (((int)DAT_83c793cc <= (int)DAT_83c6ab32) || (DAT_83c6ab32 + 0x20 <= (int)DAT_83c793cc))
    goto LAB_83c1846c;
    argument2 = param_1[2];
    pHVar2 = h1_gui->api_858;
    uVar4 = 0x6d;
    uVar3 = 0x6d;
LAB_83c1866c:
    *param_1 = 0x10;
    param_1[1] = uVar3;
LAB_83c185a8:
    (*pHVar2)(0x10,uVar4,argument2);
    uVar4 = 1;
  }
  else {
LAB_83c1846c:
    if (((int)DAT_83c6ab28 < (int)DAT_83c79414) && ((int)DAT_83c79414 < DAT_83c6ab28 + 0x20)) {
      if (((int)DAT_83c793cc <= (int)DAT_83c6ab2a) || (DAT_83c6ab2a + 0x20 <= (int)DAT_83c793cc))
      goto LAB_83c184bc;
      uVar4 = (uint)DAT_83cc103e;
      goto LAB_83c1858c;
    }
LAB_83c184bc:
    if (((int)DAT_83c6ab2c < (int)DAT_83c79414) && ((int)DAT_83c79414 < DAT_83c6ab2c + 0x20)) {
      if (((int)DAT_83c6ab2e < (int)DAT_83c793cc) && ((int)DAT_83c793cc < DAT_83c6ab2e + 0x20)) {
        uVar4 = (uint)DAT_83cc1040;
        goto LAB_83c1858c;
      }
    }
    if (((int)DAT_83c6abb8 < (int)DAT_83c79414) && ((int)DAT_83c79414 < DAT_83c6abb8 + 0x18)) {
      if ((DAT_83c6abba + -0x1c < (int)DAT_83c793cc) && ((int)DAT_83c793cc < DAT_83c6abba + -4)) {
        if (DAT_83c79470 != 1) goto LAB_83c18408;
switchD_83c18690_caseD_4:
        uVar4 = (uint)DAT_83cc103c;
        goto LAB_83c1858c;
      }
    }
    if ((int)DAT_83c6abb8 < (int)DAT_83c79414) {
      if (DAT_83c6abb8 + 0x18 <= (int)DAT_83c79414) {
        return 0;
      }
      if (((int)DAT_83c6abba < (int)DAT_83c793cc) && ((int)DAT_83c793cc < DAT_83c6abba + 0x18)) {
        if (DAT_83cc6692 == 0) {
          if (DAT_83cc6696 == 0) goto LAB_83c18408;
switchD_83c18690_caseD_2:
          uVar4 = (uint)DAT_83cc1030;
        }
        else {
switchD_83c18690_caseD_3:
          uVar4 = (uint)DAT_83cc1032;
        }
LAB_83c1858c:
        argument2 = param_1[2];
        pHVar2 = h1_gui->api_858;
        *param_1 = 0x10;
        param_1[1] = uVar4;
        goto LAB_83c185a8;
      }
    }
LAB_83c18408:
    uVar4 = 0;
  }
  return uVar4;
}
