#include "recovered.h"

uint game_83c0abb0(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;

  uVar4 = (uint)(ushort)DAT_83c79b00;
  uVar6 = 0;
  uVar5 = 0;
  if (uVar4 != 0) {
    iVar2 = 0;
    iVar3 = DAT_83c79464;
    do {
      cVar1 = *(char *)(iVar2 + iVar3 + 1);
      if ((cVar1 != -1) && (cVar1 != '\0')) {
        *(char *)(iVar2 + iVar3 + 1) = cVar1 + -1;
        iVar3 = DAT_83c79464;
        if (*(char *)(iVar2 + DAT_83c79464 + 1) == '\0') {
          uVar4 = (uint)(ushort)DAT_83c79b00;
          uVar6 = 1;
        }
        else {
          uVar4 = (uint)(ushort)DAT_83c79b00;
        }
      }
      uVar5 = uVar5 + 1 & 0xffff;
      iVar2 = uVar5 << 2;
    } while (uVar5 < uVar4);
  }
  uVar4 = (uint)FIELD2(DAT_83c79afc,2);
  uVar5 = 0;
  if (uVar4 != 0) {
    iVar2 = 0;
    iVar3 = DAT_83c793b8;
    do {
      cVar1 = *(char *)(iVar2 + iVar3 + 1);
      if ((cVar1 != -1) && (cVar1 != '\0')) {
        *(char *)(iVar2 + iVar3 + 1) = cVar1 + -1;
        iVar3 = DAT_83c793b8;
        if (*(char *)(iVar2 + DAT_83c793b8 + 1) == '\0') {
          uVar4 = (uint)FIELD2(DAT_83c79afc,2);
          uVar6 = 1;
        }
        else {
          uVar4 = (uint)FIELD2(DAT_83c79afc,2);
        }
      }
      uVar5 = uVar5 + 1 & 0xffff;
      iVar2 = uVar5 << 2;
    } while (uVar5 < uVar4);
  }
  uVar4 = 0;
  iVar3 = 0;
  do {
    if ((&DAT_83cdc910)[uVar4 * 0xe + iVar3 * 0x10] != 0) {
      uVar5 = game_83c0af54(uVar4);
      uVar6 = uVar6 | uVar5;
    }
    uVar4 = uVar4 + 1 & 0xffff;
    iVar3 = uVar4 << 1;
  } while (uVar4 < 0x14);
  return uVar6;
}
