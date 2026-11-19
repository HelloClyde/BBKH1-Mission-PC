#include "recovered.h"

uint game_83c4b9ec(int param_1,short param_2,uint param_3,uint param_4)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  undefined *puVar4;
  short *psVar5;

  uVar3 = (uint)(ushort)param_2;
  uVar2 = game_83c1dff4(uVar3);
  if ((uVar2 != 0) &&
     (psVar5 = &DAT_83cc5310 + (param_3 & 0xff) * 2 + (param_4 & 0xff) * 0x5b,
     (ushort)(&DAT_83cc5312)[(param_3 & 0xff) * 2 + (param_4 & 0xff) * 0x5b] == uVar3)) {
    puVar4 = &DAT_83c6c668;
    if (*psVar5 != 0) {
      puVar4 = &DAT_83c6c67c;
      if ((int)((uint)*(ushort *)(uVar2 + 0x1c) * 100) <= DAT_83cc6624) {
        uVar3 = game_83c492a0(param_1 + 0xb8,0x33,uVar3);
        if (uVar3 == 0) {
          return 0;
        }
        uVar1 = *(ushort *)(uVar2 + 0x1c);
        DAT_83c79488 = 1;
        *psVar5 = *psVar5 + -1;
        DAT_83cc6624 = DAT_83cc6624 + (uint)uVar1 * -100;
        return 1;
      }
    }
    game_83c13910((uint)puVar4,0x32,0);
  }
  return 0;
}
