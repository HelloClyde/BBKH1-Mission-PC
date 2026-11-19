#include "recovered.h"

uint game_83c13760(int param_1)

{
  _Alignas(16) byte native_locals[56];
  bool bVar1;
  uint uVar2;



  bVar1 = true;
  do {
    (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
    if ((*(int *)(native_locals+0)) == 0x10) {
LAB_83c1380c:
      bVar1 = false;
LAB_83c137c0:
      uVar2 = (uint)(*(ushort *)(native_locals+4));
      if (((*(int *)(native_locals+0)) == 0x10) && (DAT_83cc1050 == uVar2)) {
        uVar2 = game_83c15970();
      }
    }
    else {
      if ((*(int *)(native_locals+0)) < 0x11) {
        if ((*(int *)(native_locals+0)) == 1) goto LAB_83c1380c;
        goto LAB_83c137c0;
      }
      if ((*(int *)(native_locals+0)) != 0x144) goto LAB_83c137c0;
      if (param_1 < 1) goto LAB_83c1380c;
      param_1 = param_1 + -1;
      uVar2 = 0;
    }
    if (!bVar1) {
      return uVar2;
    }
  } while( true );
}
