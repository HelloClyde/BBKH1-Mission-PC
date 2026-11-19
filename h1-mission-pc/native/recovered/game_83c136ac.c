#include "recovered.h"

uint game_83c136ac(int param_1)

{
  _Alignas(16) byte native_locals[56];
  bool bVar1;
  uint in_v0;
  int iVar2;



  if (param_1 != 0) {
    bVar1 = true;
    iVar2 = 0;
    do {
      (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
      if (((*(int *)(native_locals+0)) == 0x144) && (iVar2 = iVar2 + 1, iVar2 == param_1)) {
        bVar1 = false;
      }
      in_v0 = (uint)(*(ushort *)(native_locals+4));
      if (((*(int *)(native_locals+0)) == 0x10) && (DAT_83cc1050 == in_v0)) {
        in_v0 = game_83c15970();
      }
    } while (bVar1);
  }
  return in_v0;
}
