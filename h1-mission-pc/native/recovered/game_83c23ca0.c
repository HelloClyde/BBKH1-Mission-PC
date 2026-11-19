#include "recovered.h"

int game_83c23ca0(uchar param_1,ushort param_2,ushort param_3,uint param_4,uint param_5)

{
  char cVar1;
  ushort *puVar2;
  short sVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;

  iVar6 = (int)DAT_83cc1064;
  iVar5 = iVar6;
  if (0 < iVar6) {
    pcVar4 = (char *)(DAT_83cc1068 + 10);
    do {
      iVar6 = iVar6 + -1;
      if (*pcVar4 == '\0') {
        iVar5 = iVar5 + -1;
      }
      pcVar4 = pcVar4 + 0x14;
    } while (iVar6 != 0);
  }
  iVar6 = -1;
  if (iVar5 <= DAT_83cc1060 + -1) {
    iVar6 = 0;
    if (DAT_83cc1064 < 1) {
      iVar5 = 0;
    }
    else {
      pcVar4 = (char *)(DAT_83cc1068 + 10);
      do {
        cVar1 = *pcVar4;
        iVar5 = iVar6 << 2;
        pcVar4 = pcVar4 + 0x14;
        if (cVar1 == '\0') break;
        iVar6 = (iVar6 + 1) * 0x10000 >> 0x10;
        iVar5 = iVar6 << 2;
      } while (iVar6 < DAT_83cc1064);
    }
    sVar3 = DAT_83cc1064 + 1;
    if (DAT_83cc1064 != iVar6) {
      sVar3 = DAT_83cc1064;
    }
    DAT_83cc1064 = sVar3;
    iVar5 = (iVar5 + iVar6) * 4;
    *(uchar *)(iVar5 + DAT_83cc1068 + 10) = param_1;
    puVar2 = (ushort *)(iVar5 + DAT_83cc1068);
    *(uint *)(puVar2 + 8) = param_5;
    puVar2[3] = 0xffff;
    *puVar2 = param_2;
    puVar2[1] = param_3;
    *(uint *)(puVar2 + 6) = param_4;
    puVar2[2] = 0xffff;
    sVar3 = (short)iVar6;
    game_83c221c0(sVar3);
    if ((int)DAT_83cc1066 <= DAT_83cc1062 + -1) {
      if (1 < *(byte *)(*(int *)(iVar5 + DAT_83cc1068 + 0xc) + 0x11)) {
        game_83c22420(sVar3);
      }
      game_83c22628(sVar3);
    }
  }
  return iVar6;
}
