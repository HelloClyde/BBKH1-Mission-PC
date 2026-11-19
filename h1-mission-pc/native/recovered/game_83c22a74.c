#include "recovered.h"

uint game_83c22a74(uint param_1,short *param_2,ushort *param_3,ushort *param_4)

{
  char cVar1;
  short sVar2;
  short sVar3;
  int in_v0;
  short *psVar4;
  uint uVar5;
  int in_v1;
  ushort uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  char *pcVar11;
  int iVar12;

  psVar4 = (short *)(in_v0 * 4 + in_v1);
  sVar2 = psVar4[1];
  sVar3 = FIELD2(DAT_83c79af4,2) - *psVar4;
  uVar6 = *psVar4 + (sVar2 >> 1);
  uVar5 = (uint)*(byte *)(*(int *)(psVar4 + 6) + 0x11);
  iVar7 = *(int *)(psVar4 + 6) + 0x14;
  uVar10 = 0;
  if (uVar5 == 0) {
    iVar9 = 0;
    iVar12 = 0;
  }
  else {
    iVar9 = 0;
    iVar12 = 0;
    iVar8 = 0;
    do {
      pcVar11 = (char *)(iVar8 + iVar7);
      cVar1 = ((char *)(iVar9 + iVar7))[1];
      if ((cVar1 < pcVar11[1]) || ((pcVar11[1] == cVar1 && (*pcVar11 < *(char *)(iVar9 + iVar7)))))
      {
        iVar9 = iVar8;
      }
      cVar1 = *(char *)(iVar12 + iVar7);
      if ((cVar1 < *pcVar11) ||
         ((*pcVar11 == cVar1 && (pcVar11[1] < ((char *)(iVar12 + iVar7))[1])))) {
        iVar12 = uVar10 << 2;
      }
      uVar10 = uVar10 + 1 & 0xff;
      iVar8 = uVar10 << 2;
    } while (uVar10 < uVar5);
  }
  pcVar11 = (char *)(iVar9 + iVar7);
  *param_2 = uVar6 + (short)*pcVar11;
  uVar5 = (uint)(ushort)(sVar3 + (short)(sVar2 + 1 >> 1));
  iVar9 = uVar5 + (int)((char *)(iVar12 + iVar7))[1];
  *param_3 = (ushort)iVar9;
  uVar10 = (int)((((uint)uVar6 + (int)*(char *)(iVar12 + iVar7) + iVar9) - (uint)FIELD2(DAT_83c79af4,2))
                * 0x10000) >> 0x10;
  uVar5 = (int)((((uint)uVar6 + (int)*pcVar11 + uVar5 + (int)pcVar11[1]) - (uint)FIELD2(DAT_83c79af4,2))
               * 0x10000) >> 0x10;
  if ((int)uVar10 < (int)uVar5) {
    uVar5 = uVar10;
  }
  *param_4 = (ushort)uVar5;
  return uVar5;
}
