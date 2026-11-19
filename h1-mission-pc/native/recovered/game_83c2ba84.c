#include "recovered.h"

uint game_83c2ba84(void)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;

  uVar2 = 1;
  if ((ushort)DAT_83c79b00 != 0) {
    DAT_83c79464 = (*h1_gui->api_860)((uint)(ushort)DAT_83c79b00 << 2);
    uVar2 = 0;
    if (DAT_83c79464 != 0) {
      uVar6 = 0;
      if ((ushort)DAT_83c79b00 == 0) {
        uVar2 = 1;
      }
      else {
        do {
          iVar5 = uVar6 * 8;
          uVar2 = game_83c2dd50(*(short *)(iVar5 + DAT_83c79b1c + 4));
          iVar4 = uVar6 * 4;
          if (uVar2 == 0) {
            return 0;
          }
          iVar3 = iVar5 + DAT_83c79b1c;
          puVar1 = (undefined1 *)(iVar4 + DAT_83c79464);
          *(undefined2 *)(puVar1 + 2) = *(undefined2 *)(iVar3 + 4);
          *puVar1 = *(undefined1 *)(iVar3 + 6);
          if (*(char *)(uVar2 + 0x10) == '\x01') {
            *(undefined1 *)(iVar4 + DAT_83c79464 + 1) = 0xff;
          }
          else {
            *(undefined1 *)(iVar4 + DAT_83c79464 + 1) = *(undefined1 *)(iVar5 + DAT_83c79b1c + 7);
          }
          uVar6 = uVar6 + 1 & 0xffff;
          uVar2 = 1;
        } while (uVar6 < (ushort)DAT_83c79b00);
      }
    }
  }
  return uVar2;
}
