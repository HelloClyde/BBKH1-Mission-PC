#include "recovered.h"

uint game_83c09984(int param_1,short param_2,short param_3)

{
  undefined2 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uchar *puVar7;
  uint uVar8;

  if ((ushort)(*(short *)(param_1 + 0x22) - 1U) < 15000) {
    uVar8 = 0;
    iVar2 = 0;
    do {
      if ((&DAT_83cc6620)[(iVar2 * 4 + uVar8 * -5) * 4] == 0) {
        if (4 < uVar8) {
          return 0;
        }
        iVar2 = uVar8 * 0x7d8;
        game_83c510ac((uchar *)(&DAT_83cc6620 + uVar8 * 0x3ec),'\0',0x7d8);
        uVar1 = *(undefined2 *)(param_1 + 0x22);
        (&DAT_83cc6623)[iVar2] = 2;
        (&DAT_83cc6620)[uVar8 * 0x3ec] = uVar1;
        (&UNK_83cc6622)[iVar2] = 1;
        (&DAT_83cc6658)[uVar8 * 0x3ec] = (ushort)*(byte *)(param_1 + 0x21);
        uVar1 = *(undefined2 *)(param_1 + 0x28);
        *(uint *)(&UNK_83cc665c + iVar2) = (uint)*(ushort *)(param_1 + 0x24);
        (&DAT_83cc667c)[uVar8 * 0x3ec] = uVar1;
        (&DAT_83cc66a7)[iVar2] = *(undefined1 *)(param_1 + 0x2a);
        uVar3 = game_83c1d918((uint)*(ushort *)(param_1 + 0x22));
        if (uVar3 != 0xfffffff0) {
          *(undefined2 *)(&UNK_83cc666c + iVar2) = *(undefined2 *)(uVar3 + 0x16);
          *(undefined2 *)(&DAT_83cc666e + iVar2) = *(undefined2 *)(uVar3 + 0x18);
          *(undefined2 *)(&DAT_83cc6670 + iVar2) = *(undefined2 *)(uVar3 + 0x1a);
          *(undefined2 *)(&UNK_83cc6672 + iVar2) = *(undefined2 *)(uVar3 + 0x1c);
          *(undefined2 *)(&UNK_83cc6678 + iVar2) = *(undefined2 *)(uVar3 + 0x1e);
          (&DAT_83cc668c)[uVar8 * 0x3ec] = *(undefined2 *)(uVar3 + 0x20);
          (&DAT_83cc667a)[uVar8 * 0x3ec] = *(undefined2 *)(uVar3 + 0x20);
          *(undefined2 *)(&UNK_83cc6680 + iVar2) = *(undefined2 *)(uVar3 + 0x14);
          (&DAT_83cc66d2)[uVar8 * 0x3ec] = *(undefined2 *)(uVar3 + 0x26);
          if ((*(ushort *)(uVar3 + 0x2c) != 0) &&
             (puVar7 = (uchar *)game_83c1d918((uint)*(ushort *)(uVar3 + 0x2c)),
             puVar7 != (uchar *)0x0)) {
            game_83c510d4(&DAT_83cc6830 + iVar2,puVar7,0x3c);
            (&DAT_83cc6824)[uVar8 * 0x3ec] = *(undefined2 *)(uVar3 + 0x2c);
            (&UNK_83cc682b)[iVar2] = 0;
            *(undefined2 *)(&UNK_83cc682e + iVar2) = 0;
            (&DAT_83cc6826)[uVar8 * 0x3ec] = 0;
            (&DAT_83cc6828)[iVar2] = 0;
            (&DAT_83cc6829)[iVar2] = 0;
            *(undefined2 *)(&UNK_83cc682c + iVar2) = 0;
          }
          iVar2 = uVar8 * 0x7d8;
          uVar4 = (*h1_gui->api_88c)();
          uVar6 = uVar4 + 7;
          if (-1 < (int)uVar4) {
            uVar6 = uVar4;
          }
          iVar5 = game_83c67de0(uVar4 + ((int)uVar6 >> 3) * -8);
          (&DAT_83cc66a8)[iVar2] = (char)iVar5;
          (&UNK_83cc66aa)[iVar2] = 0;
          (&DAT_83cc66ab)[iVar2] = 0;
          (&DAT_83cc66ac)[iVar2] = 0;
          (&DAT_83cc66c2)[iVar2] = 1;
          uVar6 = (*h1_gui->api_88c)();
          iVar5 = game_83c67de0((int)uVar6 % 5);
          (&DAT_83cc66c3)[iVar2] = (char)iVar5 + '\n';
          (&DAT_83cc66ca)[iVar2] = (&DAT_83cc66ca)[iVar2] | 1;
          *(undefined2 *)(&UNK_83cc66c4 + iVar2) = *(undefined2 *)(&UNK_83cc665c + iVar2);
          (&UNK_83cc66c9)[iVar2] = 1;
          *(undefined2 *)(&DAT_83cc66c6 + iVar2) = 0;
          (&DAT_83cc66c8)[iVar2] = 0;
          (&DAT_83cc66cb)[iVar2] = 0;
          (&DAT_83cc66a9)[iVar2] = 0;
          game_83c2c598((int)param_2,param_3,&DAT_83cc66ce + uVar8 * 0x3ec,
                       &DAT_83cc66d0 + uVar8 * 0x3ec);
          uVar8 = game_83c2dd50((&DAT_83cc66d2)[uVar8 * 0x3ec]);
          if (uVar8 == 0) {
            return 0;
          }
          game_83c2dbc4(param_2,param_3);
          iVar5 = game_83c23ca0('\x02',param_2,param_3,uVar8,(uint)(&DAT_83cc66a8 + iVar2));
          *(short *)(&UNK_83cc66cc + iVar2) = (short)iVar5;
          resource_release((uint)*(ushort *)(uVar3 + 0x2c));
          resource_release((uint)*(ushort *)(param_1 + 0x22));
          return 1;
        }
        return 0;
      }
      uVar8 = uVar8 + 1 & 0xff;
      iVar2 = uVar8 << 6;
    } while (uVar8 < 5);
  }
  return 0;
}
