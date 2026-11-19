#include "recovered.h"

uint game_83c0d9d0(ushort param_1,short param_2,short param_3,uchar param_4,uchar param_5,
                 uchar param_6,ushort param_7,ushort param_8,ushort param_9,ushort param_10,
                 uchar param_11,uchar param_12)

{
  byte bVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uchar *puVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uchar *puVar12;

  uVar3 = (uint)param_1;
  uVar7 = 0xffff;
  if (uVar3 - 1 < 15000) {
    for (uVar10 = 0; (&DAT_83caa9b0)[uVar10 * 0xd4] != 0; uVar10 = uVar10 + 1 & 0xffff) {
    }
    uVar7 = 0xffff;
    if (uVar10 < 0x32) {
      iVar9 = uVar10 * 0x1a8;
      game_83c510ac((uchar *)(&DAT_83caa9b0 + uVar10 * 0xd4),'\0',0x1a8);
      (&UNK_83caa9b2)[iVar9] = 2;
      (&DAT_83caa9b0)[uVar10 * 0xd4] = param_1;
      uVar4 = game_83c1d918(uVar3);
      puVar12 = (uchar *)(uVar4 + 0x10);
      uVar7 = 0xffff;
      if (puVar12 != (uchar *)0x0) {
        game_83c510d4(&UNK_83caa9b8 + iVar9,puVar12,0x18);
        uVar11 = 0;
        *(undefined2 *)(&DAT_83caa9d0 + iVar9) = (&DAT_83caa9c8)[uVar10 * 0xd4];
        *(undefined2 *)(&DAT_83caa9ec + iVar9) = *(undefined2 *)(uVar4 + 0x28);
        (&UNK_83caa9e7)[iVar9] = *(undefined1 *)(uVar4 + 0x10);
        iVar5 = 0;
        do {
          if (*(ushort *)(puVar12 + iVar5 + 0x1c) == 0) break;
          puVar6 = (uchar *)game_83c1d918((uint)*(ushort *)(puVar12 + iVar5 + 0x1c));
          iVar8 = iVar9 + uVar11 * 0x48;
          if (puVar6 != (uchar *)0x0) {
            game_83c510d4(&UNK_83caaa0c + iVar8,puVar6,0x3c);
            (&DAT_83caaa00)[uVar11 * 0x24 + uVar10 * 0xd4] = *(undefined2 *)(puVar12 + iVar5 + 0x1c)
            ;
            (&UNK_83caaa07)[iVar8] = 0;
            *(undefined2 *)(&UNK_83caaa0a + iVar8) = 0;
            *(undefined2 *)(&DAT_83caaa02 + iVar8) = 0;
            (&DAT_83caaa04)[iVar8] = 0;
            (&DAT_83caaa05)[iVar8] = 0;
            *(undefined2 *)(&UNK_83caaa08 + iVar8) = 0;
          }
          uVar11 = uVar11 + 1 & 0xffff;
          iVar5 = uVar11 << 1;
        } while (uVar11 < 4);
        iVar9 = uVar10 * 0x1a8;
        (&DAT_83caa9e0)[iVar9] = 1;
        (&DAT_83caa9dc)[iVar9] = param_4;
        (&DAT_83caa9e1)[iVar9] = param_5;
        *(undefined2 *)(&DAT_83caa9f4 + iVar9) = *(undefined2 *)(&UNK_83caa9ce + iVar9);
        (&DAT_83caa9df)[iVar9] = 1;
        (&DAT_83caa9de)[iVar9] = 0;
        game_83c2c598((int)param_2,param_3,&DAT_83caa9f0 + uVar10 * 0xd4,
                     &DAT_83caa9f2 + uVar10 * 0xd4);
        (&DAT_83caa9e2)[iVar9] = param_6;
        game_83c510ac(&DAT_83cc0ef0 + uVar10 * 4,'\0',4);
        bVar1 = (&DAT_83caa9e5)[iVar9];
        sVar2 = *(short *)(&DAT_83caa9f4 + iVar9);
        (&DAT_83cc0ef0)[uVar10 * 4] = param_6;
        (&DAT_83caa9e5)[iVar9] = bVar1 | 1;
        *(ushort *)(&UNK_83caab26 + iVar9) = param_7;
        *(ushort *)(&UNK_83caab28 + iVar9) = param_8;
        (&DAT_83caa9fa)[iVar9] = param_11;
        *(ushort *)(&DAT_83caa9f6 + iVar9) = param_9;
        (&DAT_83caa9dd)[iVar9] = 0;
        *(ushort *)(&DAT_83caa9f8 + iVar9) = param_10;
        (&DAT_83caa9fb)[iVar9] = param_12;
        uVar4 = game_83c2dd50(sVar2);
        uVar7 = 0xffff;
        if (uVar4 != 0) {
          *(undefined2 *)(&UNK_83caa9fc + iVar9) = *(undefined2 *)(uVar4 + 4);
          *(undefined2 *)(&UNK_83caa9fe + iVar9) = *(undefined2 *)(uVar4 + 6);
          game_83c2dbc4(param_2,param_3);
          iVar5 = game_83c23ca0('\x06',param_2,param_3,uVar4,(uint)(&DAT_83caa9dc + iVar9));
          *(short *)(&DAT_83caa9ee + iVar9) = (short)iVar5;
          resource_release((uint)*(ushort *)(puVar12 + uVar11 * 2 + 0x1c));
          resource_release(uVar3);
          uVar7 = uVar10;
        }
      }
    }
  }
  return uVar7;
}
