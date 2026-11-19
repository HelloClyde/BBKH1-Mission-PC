#include "recovered.h"

uint game_83c00778(int param_1)

{
  uint uVar1;
  ushort uVar2;

  uVar1 = (uint)(*(uint *)(param_1 + 0x3c) < *(uint *)(param_1 + 0x48));
  if (uVar1 == 0) {
    uVar1 = 0;
    if (*(ushort *)(param_1 + 0x38) < 99) {
      *(ushort *)(param_1 + 0x38) = *(ushort *)(param_1 + 0x38) + 1;
      uVar2 = *(short *)(param_1 + 0x72) + 5;
      *(ushort *)(param_1 + 0x72) = uVar2;
      if (99 < uVar2) {
        *(undefined2 *)(param_1 + 0x72) = 99;
      }
      if ((*(ushort *)(param_1 + 0x38) & 1) == 0) {
        *(short *)(param_1 + 0x76) = *(short *)(param_1 + 0x76) + 1;
      }
      game_83c013b0(param_1,'\n','\0');
      game_83c013b0(param_1,'\n','\x01');
      DAT_83cc667c = DAT_83cc668e;
      DAT_83cc667a = DAT_83cc668c;
      DAT_83cc667e = DAT_83cc6690;
      *(undefined4 *)(param_1 + 0x40) = 0;
      uVar1 = game_83c37b40(0x62,'\x02',*(ushort *)(param_1 + 0x38) - 1 & 0xffff);
      *(undefined1 *)(param_1 + 0x90) = 0x80;
    }
  }
  return uVar1;
}
