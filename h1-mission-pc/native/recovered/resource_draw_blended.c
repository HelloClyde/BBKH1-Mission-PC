#include "recovered.h"

uint resource_draw_blended(uint param_1,short param_2,short param_3,short param_4,short param_5,short param_6
                 ,short param_7,uint param_8,uint param_9,uint param_10)

{
  _Alignas(16) byte native_locals[64];
  int iVar1;
  uint argument1;
  uint uVar2;
  uint uVar3;
  uint argument0;
  uint argument1_00;



  argument0 = (uint)param_2;
  uVar3 = param_1 & 0xffff;
  argument1_00 = (uint)param_3;
  if (-1 < (int)(argument0 + (int)param_4 + -1)) {
    if (0x1df < (int)argument0) {
      return 0;
    }
    if ((int)(argument1_00 + (int)param_5 + -1) < 0) {
      return 0;
    }
    if ((int)argument1_00 < 0x110) {
      (*(char * *)(native_locals+4)) = &DAT_83cc1080 + uVar3;
      if (*(*(char * *)(native_locals+4)) == '\0') {
        argument1 = resource_load(uVar3,(int *)&(*(uint *)(native_locals+0)));
        if (argument1 == 0) {
          return 0;
        }
        uVar2 = (*h1_gui->api_98c)((uint)(&DAT_83c7e860 + uVar3 * 0xc),argument1,param_9,(*(uint *)(native_locals+0)));
        if (uVar2 == 0) {
          return 0;
        }
        (*h1_gui->api_864)(argument1);
        *(*(char * *)(native_locals+4)) = '\x01';
        (&DAT_83cafd40)[uVar3] = 0;
      }
      iVar1 = uVar3 * 0xc;
      (*h1_gui->api_8c8)(argument0,argument1_00,(int)param_4,(int)param_5,(int)param_6,(int)param_7,
                         *(uint *)(&DAT_83c7e860 + iVar1),*(uint *)(&DAT_83c7e864 + iVar1),
                         *(uint *)(&DAT_83c7e868 + iVar1),param_8,param_9,param_10);
      return 1;
    }
  }
  return 0;
}
