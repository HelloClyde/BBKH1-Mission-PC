#include "recovered.h"

uint game_83c3c4e0(ushort param_1,int param_2,uint param_3,uchar *param_4)

{
  _Alignas(16) byte native_locals[72];
  uint uVar1;
  uchar uVar2;




  if (param_1 < 15000) {
    uVar1 = game_83c3bf3c((uint)param_1,0,param_4,'\x01');
  }
  else {
    uVar1 = 0;
    if (param_2 != 0) {
      (*(uint *)(native_locals+0)) = resource_load((uint)*(ushort *)(&DAT_83c6b18e + (uint)*(byte *)(param_2 + 1) * 2),
                               (*(int (*)[2])(native_locals+32)));
      if ((*(uint *)(native_locals+0)) == 0) {
        (*(int *)(native_locals+4)) = 0;
      }
      else {
        (*(int *)(native_locals+4)) = (*(int (*)[2])(native_locals+32))[0];
        if ((*(int (*)[2])(native_locals+32))[0] != 0) {
          (*h1_system->api_50)((uint)&(*(uint *)(native_locals+0)));
        }
      }
      uVar2 = *param_4;
      if (((*(uint *)(native_locals+0)) != 0) && ((*(int *)(native_locals+4)) != 0)) {
        (*h1_system->api_5c)((uint)uVar2,(uint)&(*(uint *)(native_locals+0)),1,1);
        uVar2 = *param_4;
      }
      uVar1 = (uint)((byte)(uVar2 + 1) < 8);
      *param_4 = uVar2 + 1;
      if (uVar1 == 0) {
        uVar1 = 3;
        *param_4 = '\x03';
      }
    }
  }
  return uVar1;
}
