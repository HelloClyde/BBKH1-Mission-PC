#include "recovered.h"

uint game_83c30e6c(short param_1,short param_2,short param_3,short param_4)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  int iVar2;





  game_83c2c240(param_1,param_2,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  game_83c2c240(param_3,param_4,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
  iVar2 = (int)(short)(*(ushort *)(native_locals+4));
  iVar1 = (int)(short)(*(ushort *)(native_locals+0));
  if ((iVar2 == iVar1) && ((short)(*(ushort *)(native_locals+6)) + -2 == (int)(short)(*(ushort *)(native_locals+2)))) {
    return 1;
  }
  if ((iVar2 + -1 == iVar1) && ((*(ushort *)(native_locals+6)) == (*(ushort *)(native_locals+2)))) {
    return 1;
  }
  if ((iVar2 + 1 == iVar1) && ((*(ushort *)(native_locals+6)) == (*(ushort *)(native_locals+2)))) {
    return 1;
  }
  if ((iVar2 == iVar1) && ((short)(*(ushort *)(native_locals+6)) + 2 == (int)(short)(*(ushort *)(native_locals+2)))) {
    return 1;
  }
  iVar1 = (int)(short)(*(ushort *)(native_locals+4));
  if (((*(ushort *)(native_locals+6)) & 1) == 0) {
    if (((iVar1 == (short)(*(ushort *)(native_locals+0))) || (iVar1 + 1 == (int)(short)(*(ushort *)(native_locals+0)))) &&
       ((short)(*(ushort *)(native_locals+6)) + -1 == (int)(short)(*(ushort *)(native_locals+2)))) {
      return 1;
    }
    if (((int)(short)(*(ushort *)(native_locals+4)) == (int)(short)(*(ushort *)(native_locals+0))) &&
       ((short)(*(ushort *)(native_locals+6)) + 1 == (int)(short)(*(ushort *)(native_locals+2)))) {
      return 1;
    }
    if ((short)(*(ushort *)(native_locals+4)) + 1 != (int)(short)(*(ushort *)(native_locals+0))) {
      return 0;
    }
  }
  else {
    if (((iVar1 + -1 == (int)(short)(*(ushort *)(native_locals+0))) || (iVar1 == (short)(*(ushort *)(native_locals+0)))) &&
       ((short)(*(ushort *)(native_locals+6)) + -1 == (int)(short)(*(ushort *)(native_locals+2)))) {
      return 1;
    }
    if (((short)(*(ushort *)(native_locals+4)) + -1 == (int)(short)(*(ushort *)(native_locals+0))) &&
       ((short)(*(ushort *)(native_locals+6)) + 1 == (int)(short)(*(ushort *)(native_locals+2)))) {
      return 1;
    }
    if ((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+0))) {
      return 0;
    }
  }
  if ((short)(*(ushort *)(native_locals+6)) + 1 != (int)(short)(*(ushort *)(native_locals+2))) {
    return 0;
  }
  return 1;
}
