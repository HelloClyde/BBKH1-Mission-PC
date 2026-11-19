#include "recovered.h"

uint game_83c1ccc4(uint param_1,ushort param_2,ushort param_3,uint param_4,short param_5,
                 short param_6,uint param_7,uint param_8,uint param_9)

{
  _Alignas(16) byte native_locals[104];
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint argument0;
  uint uVar4;
  uint argument1;
  int iVar5;











  argument0 = (uint)param_5;
  uVar4 = param_1 & 0xffff;
  argument1 = (uint)param_6;
  if (-1 < (int)(argument0 + param_2 + -1)) {
    if (0x1df < (int)argument0) {
      return 0;
    }
    if ((int)(argument1 + param_3 + -1) < 0) {
      return 0;
    }
    if (0x10f < (int)argument1) {
      return 0;
    }
    if (param_2 == 0) {
      return 0;
    }
    if (param_3 == 0) {
      return 0;
    }
    (*(char * *)(native_locals+28)) = &DAT_83cc1080 + uVar4;
    (*(int *)(native_locals+44)) = uVar4 << 1;
    if (*(*(char * *)(native_locals+28)) == '\0') {
      (*(uint *)(native_locals+24)) = resource_load(uVar4,(int *)&(*(uint *)(native_locals+16)));
      if ((*(uint *)(native_locals+24)) == 0) {
        return 0;
      }
      (*(int *)(native_locals+44)) = uVar4 * 2;
      uVar1 = (*h1_gui->api_98c)((uint)(&DAT_83c7e860 + uVar4 * 0xc),(*(uint *)(native_locals+24)),param_8,(*(uint *)(native_locals+16)));
      if (uVar1 == 0) {
        return 0;
      }
      (*h1_gui->api_864)((*(uint *)(native_locals+24)));
      (&DAT_83cafd40)[uVar4] = 0;
      *(*(char * *)(native_locals+28)) = '\x01';
    }
    (*(undefined * *)(native_locals+32)) = &DAT_83c7e860 + ((*(int *)(native_locals+44)) + uVar4) * 4;
    (*h1_gui->api_9f4)((uint)(*(undefined1 (*)[2])(native_locals+0)),(uint)(*(undefined * *)(native_locals+32)));
    (*(uint *)(native_locals+36)) = (uint)(short)param_2;
    iVar5 = (int)(*(short *)(native_locals+2)) / (int)(uint)param_2;
    (*(uint *)(native_locals+40)) = (uint)(short)param_3;
    if (param_2 == 0) {
      trap(7);
    }
    if (-1 < (int)(argument0 + (*(uint *)(native_locals+36)) + -1)) {
      if ((int)(argument1 + (*(uint *)(native_locals+40)) + -1) < 0) {
        return 0;
      }
      if (*(*(char * *)(native_locals+28)) == '\0') {
        uVar1 = resource_load(uVar4,(int *)&(*(uint *)(native_locals+20)));
        if (uVar1 == 0) {
          return 0;
        }
        uVar2 = (*h1_gui->api_98c)((uint)(*(undefined * *)(native_locals+32)),uVar1,param_8,(*(uint *)(native_locals+20)));
        if (uVar2 == 0) {
          return 0;
        }
        (*h1_gui->api_864)(uVar1);
        *(*(char * *)(native_locals+28)) = '\x01';
        (&DAT_83cafd40)[uVar4] = 0;
      }
      iVar3 = ((*(int *)(native_locals+44)) + uVar4) * 4;
      (*h1_gui->api_8c8)(argument0,argument1,(*(uint *)(native_locals+36)),(*(uint *)(native_locals+40)),
                         (int)(short)((short)((int)(param_4 & 0xffff) % iVar5) * param_2),
                         (int)(short)((short)((int)(param_4 & 0xffff) / iVar5) * param_3),
                         *(uint *)(&DAT_83c7e860 + iVar3),*(uint *)(&DAT_83c7e864 + iVar3),
                         *(uint *)(&DAT_83c7e868 + iVar3),param_7,param_8,param_9);
      return 1;
    }
  }
  return 0;
}
