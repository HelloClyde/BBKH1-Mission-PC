#include "recovered.h"

uint game_83c2c3a4(short param_1,short param_2,short param_3,short param_4)

{
  _Alignas(16) byte native_locals[56];
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;



  uVar2 = (uint)param_2;
  uVar4 = (uint)param_1;
  uVar1 = 0;
  do {
    if ((int)param_4 <= (int)uVar2) {
      return uVar1;
    }
    if ((-1 < (int)uVar2) && ((uVar2 & 1) == 0)) {
      uVar1 = (uint)((int)uVar4 < (int)param_3);
      if ((int)(DAT_83c79af8 - 1) < (int)uVar2) {
        return uVar1;
      }
      if (uVar1 != 0) {
        iVar3 = (uVar4 + uVar2 * FIELD2(DAT_83c79af4,2)) * 4;
        uVar1 = uVar4;
        do {
          if ((uVar2 & 3) == 0) {
            if ((-1 < (int)uVar1) && ((uVar1 & 1) == 0)) {
LAB_83c2c458:
              if ((int)(FIELD2(DAT_83c79af4,2) - 1) < (int)uVar1) break;
              game_83c2c598(uVar1,(short)uVar2,&(*(short *)(native_locals+0)),(*(short (*)[3])(native_locals+2)));
              (*(short *)(native_locals+0)) = ((*(short *)(native_locals+0)) + -0x20) - DAT_83c7941c;
              (*(short (*)[3])(native_locals+2))[0] = ((*(short (*)[3])(native_locals+2))[0] + -8) - DAT_83c7946a;
              if ((ushort)((*(short *)(native_locals+0)) + 0x40U) < 0x220) {
                game_83c1c9b0((uint)FIELD2(DAT_83c79af0,2),(ushort)DAT_83c79b0c,FIELD2(DAT_83c79b0c,2),
                             *(ushort *)(iVar3 + DAT_83c79b14) & 0x7fff,(*(short *)(native_locals+0)),(*(short (*)[3])(native_locals+2))[0],
                             DAT_83c7949c,1);
              }
            }
          }
          else if ((-1 < (int)uVar1) && ((uVar1 & 1) != 0)) goto LAB_83c2c458;
          uVar1 = (uint)(short)((short)uVar1 + 1);
          iVar3 = iVar3 + 4;
        } while ((int)uVar1 < (int)param_3);
      }
    }
    uVar1 = (uVar2 + 1) * 0x10000;
    uVar2 = (int)uVar1 >> 0x10;
  } while( true );
}
