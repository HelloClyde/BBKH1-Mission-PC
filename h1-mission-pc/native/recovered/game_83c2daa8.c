#include "recovered.h"

uint game_83c2daa8(short param_1,short param_2,int param_3,uint param_4,int param_5,char param_6)

{
  int in_v1;
  uint uVar1;
  int iVar2;
  int iVar3;

  iVar3 = in_v1 + (param_3 >> 0x10);
  uVar1 = 0;
  if (-1 < iVar3) {
    if ((param_5 != 0) &&
       (uVar1 = game_83c2e5a0((int)param_1,(int)param_2,(short)((uint)param_3 >> 0x10),(short)param_4
                            ), uVar1 == 0)) {
      return 0;
    }
    uVar1 = 1;
    if (param_6 == '\x01') {
      iVar2 = (int)param_2 * (uint)FIELD2(DAT_83c79af4,2) + (int)param_1;
      if ((((iVar2 < 0) ||
           (iVar2 = iVar2 * 4 + DAT_83c79b14, (*(ushort *)(iVar2 + 2) & 0x1000) == 0)) ||
          (uVar1 = (uint)*(byte *)(iVar2 + 2), uVar1 == 0)) &&
         ((iVar3 = iVar3 * 4 + DAT_83c79b14, (*(ushort *)(iVar3 + 2) & 0x800) == 0 ||
          (uVar1 = (uint)*(byte *)(iVar3 + 2), uVar1 == 0)))) {
        uVar1 = 1;
      }
      else {
        game_83c3b8b0(uVar1);
        uVar1 = 1;
      }
    }
  }
  return uVar1;
}
