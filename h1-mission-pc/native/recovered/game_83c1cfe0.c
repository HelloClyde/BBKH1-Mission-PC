#include "recovered.h"

uint game_83c1cfe0(uint param_1,uint param_2,uint param_3,uint param_4)

{
  _Alignas(16) byte native_locals[72];
  uint argument1;
  uint uVar1;
  uint uVar2;
  uint uVar3;





  uVar3 = param_2 & 0xffff;
  uVar2 = param_1 & 0xffff;
  if (uVar3 == 0) {
    return 0;
  }
  if ((param_3 & 0xffff) == 0) {
    return 0;
  }
  if ((&DAT_83cc1080)[uVar2] == '\0') {
    argument1 = resource_load(uVar2,(int *)(*(uint (*)[2])(native_locals+16)));
    if (argument1 == 0) {
      return 0;
    }
    uVar1 = (*h1_gui->api_98c)((uint)(&DAT_83c7e860 + uVar2 * 0xc),argument1,param_4,(*(uint (*)[2])(native_locals+16))[0]);
    if (uVar1 == 0) {
      return 0;
    }
    (*h1_gui->api_864)(argument1);
    (&DAT_83cc1080)[uVar2] = '\x01';
    (&DAT_83cafd40)[uVar2] = 0;
  }
  (*h1_gui->api_9f4)((uint)(*(undefined1 (*)[2])(native_locals+0)),(uint)(&DAT_83c7e860 + uVar2 * 0xc));
  if (uVar3 == 0) {
    trap(7);
  }
  return ((int)(*(short *)(native_locals+2)) / (int)uVar3) * ((int)(*(short *)(native_locals+4)) / (int)(param_3 & 0xffff)) & 0xffff;
}
