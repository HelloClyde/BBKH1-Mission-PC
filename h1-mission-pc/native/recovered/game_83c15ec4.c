#include "recovered.h"

uint game_83c15ec4(void)

{
  _Alignas(16) byte native_locals[48];
  bool bVar1;
  uint uVar2;



  bVar1 = true;
  do {
    (*h1_gui->api_854)((uint)&(*(uint *)(native_locals+0)));
    uVar2 = (*(uint *)(native_locals+0));
    if (((*(uint *)(native_locals+0)) == 0x10) || ((*(uint *)(native_locals+0)) == 1)) {
      bVar1 = false;
      if (((*(uint *)(native_locals+0)) == 0x10) && (uVar2 = (uint)(*(ushort *)(native_locals+4)), DAT_83cc1050 == uVar2)) {
        uVar2 = game_83c15970();
      }
    }
  } while (bVar1);
  return uVar2;
}
