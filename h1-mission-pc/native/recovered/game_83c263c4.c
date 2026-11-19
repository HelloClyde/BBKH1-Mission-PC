#include "recovered.h"

uint game_83c263c4(int param_1,ushort param_2,char param_3)

{
  ushort uVar1;
  ushort uVar2;
  uchar *puVar3;
  undefined *puVar4;
  uint uVar5;
  int iVar6;

  puVar3 = (uchar *)game_83c1d918((uint)param_2);
  if (puVar3 == (uchar *)0x0) {
    return 0;
  }
  if (param_3 != '\0') {
    puVar4 = &DAT_83c6bacc;
    if (*(ushort *)(param_1 + 0x38) < *(ushort *)(puVar3 + 6)) goto LAB_83c26474;
    if (*puVar3 == '\x01') {
      uVar1 = *(ushort *)(puVar3 + 8);
      puVar4 = (undefined *)0x83c6bb10;
      uVar2 = *(ushort *)(param_1 + 0x22);
    }
    else {
      if (*puVar3 != '\x02') goto LAB_83c2643c;
      uVar1 = *(ushort *)(puVar3 + 8);
      uVar2 = *(ushort *)(param_1 + 0x24);
      puVar4 = &DAT_83c6bafc;
    }
    if (uVar2 < uVar1) goto LAB_83c26474;
  }
LAB_83c2643c:
  uVar5 = 0;
  do {
    if (*(short *)(uVar5 * 0x48 + param_1 + 0x204) == 0) {
      if (uVar5 < 0x14) {
        iVar6 = param_1 + uVar5 * 0x48;
        game_83c510d4((uchar *)(iVar6 + 0x210),puVar3,0x3c);
        *(undefined1 *)(iVar6 + 0x20b) = 0;
        *(undefined2 *)(iVar6 + 0x20e) = 0;
        *(ushort *)(iVar6 + 0x204) = param_2;
        *(undefined2 *)(iVar6 + 0x206) = 0;
        *(undefined1 *)(iVar6 + 0x208) = 0;
        *(undefined1 *)(iVar6 + 0x209) = 0;
        *(undefined1 *)(iVar6 + 0x20a) = 0;
        *(undefined2 *)(iVar6 + 0x20c) = 0;
        *(char *)(param_1 + 0x82) = *(char *)(param_1 + 0x82) + '\x01';
        resource_release((uint)param_2);
        if (param_3 == '\0') {
          return 1;
        }
        game_83c13910(0x83c6baf0,100,0);
        return 1;
      }
      break;
    }
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0x14);
  puVar4 = &DAT_83c6bae0;
LAB_83c26474:
  game_83c13910((uint)puVar4,100,0);
  return 0;
}
