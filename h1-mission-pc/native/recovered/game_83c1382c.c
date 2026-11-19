#include "recovered.h"

uint game_83c1382c(int param_1)

{
  _Alignas(16) byte native_locals[56];
  bool bVar1;
  uint uVar2;



  bVar1 = true;
  do {
    uVar2 = (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
    if (param_1 == 0) {
      if ((*(int *)(native_locals+0)) == 1) goto LAB_83c138d0;
      if ((*(int *)(native_locals+0)) == 0x10) {
        bVar1 = false;
        goto LAB_83c13888;
      }
    }
    else {
      if ((*(int *)(native_locals+0)) == 0x10) {
LAB_83c138d0:
        bVar1 = false;
      }
      else if ((*(int *)(native_locals+0)) < 0x11) {
        if ((*(int *)(native_locals+0)) == 1) goto LAB_83c138d0;
      }
      else {
        uVar2 = 0x144;
        if ((*(int *)(native_locals+0)) == 0x144) {
          param_1 = param_1 + -1;
          if (param_1 == 0) {
            bVar1 = false;
          }
          goto LAB_83c13890;
        }
      }
LAB_83c13888:
      uVar2 = (uint)(*(ushort *)(native_locals+4));
      if (((*(int *)(native_locals+0)) == 0x10) && (DAT_83cc1050 == uVar2)) {
        uVar2 = game_83c15970();
      }
    }
LAB_83c13890:
    if (!bVar1) {
      return uVar2;
    }
  } while( true );
}
