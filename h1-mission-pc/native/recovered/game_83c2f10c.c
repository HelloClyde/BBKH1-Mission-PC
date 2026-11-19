#include "recovered.h"

uint game_83c2f10c(ushort param_1,short param_2,short param_3,uint param_4,uchar param_5)

{
  _Alignas(16) byte native_locals[72];
  uint argument0;
  uint argument0_00;
  uint uVar1;
  uint uVar2;



  argument0 = (*h1_gui->api_898)();
  argument0_00 = (*h1_gui->api_898)();
  if (argument0 == 0) {
    (*h1_gui->api_89c)(0);
    if (argument0_00 != 0) {
      return 0;
    }
    argument0_00 = 0;
  }
  else {
    if (argument0_00 != 0) {
      uVar2 = 0;
      (*h1_gui->api_8a0)(argument0,param_4);
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 0x10) {
          if (((*(uint *)(native_locals+4)) == 1) || ((*(uint *)(native_locals+4)) == 0x1c)) {
            (*h1_gui->api_89c)(argument0);
            (*h1_gui->api_89c)(argument0_00);
            return (*(uint *)(native_locals+4)) & 0xffff;
          }
LAB_83c2f234:
          (*h1_gui->api_8a0)(argument0_00,argument0);
          uVar1 = game_83c2ed10(param_1,param_2,param_3,(ushort)uVar2,argument0_00);
          (*h1_gui->api_8a0)(param_4,argument0_00);
          uVar2 = uVar2 + 1 & 0xffff;
          if (uVar1 <= uVar2) goto code_r0x83c2f294;
        }
        else if ((*(int *)(native_locals+0)) == 0x144) goto LAB_83c2f234;
        game_83c15d58(&(*(int *)(native_locals+0)));
      } while( true );
    }
    argument0_00 = 0;
  }
LAB_83c2f190:
  (*h1_gui->api_89c)(argument0_00);
  return 0;
code_r0x83c2f294:
  (*h1_gui->api_89c)(argument0);
  goto LAB_83c2f190;
}
