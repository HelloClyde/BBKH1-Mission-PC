#include "recovered.h"

uint game_83c329bc(short *param_1,int param_2,ushort *param_3,uchar *param_4,uchar param_5)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  short sVar5;
  int iVar6;
  short *psVar7;
  uint uVar8;

  *param_4 = '\0';
  uVar8 = (uint)param_5;
  game_83c510ac((uchar *)&DAT_83cc4b20,0xff,2000);
  game_83c510ac((uchar *)param_3,0xff,0x28);
  DAT_83cc4b20 = *(ushort *)(param_2 + 4);
  DAT_83cc4b22 = *(ushort *)(param_2 + 6);
  uVar3 = game_83c31e10(0,*(short *)(param_2 + 0x10),*(short *)(param_2 + 0x12),-0x7c322fc0);
  if (uVar3 == 0xffff) {
    uVar3 = game_83c31e10(0,*(short *)(param_2 + 0x10),*(short *)(param_2 + 0x12),-0x7c341840);
    if (uVar3 == 0xffff) {
      return 0;
    }
    psVar7 = (short *)(&DAT_83cbe7c0 + uVar3 * 0x14);
    DAT_83cc4b24 = *(ushort *)(&DAT_83cbe7c4 + uVar3 * 0x14);
  }
  else {
    psVar7 = (short *)(&DAT_83cdd040 + uVar3 * 0x14);
    DAT_83cc4b24 = *(ushort *)(&DAT_83cdd044 + uVar3 * 0x14);
  }
  uVar1 = DAT_83cc4b22;
  DAT_83cc4b26 = psVar7[3];
  uVar3 = 2;
  if ((*param_1 == *psVar7) && (param_1[1] == psVar7[1])) {
    param_3[2] = DAT_83cc4b20;
    uVar2 = DAT_83cc4b24;
    param_3[3] = uVar1;
    uVar1 = DAT_83cc4b26;
    *param_3 = uVar2;
    param_3[1] = uVar1;
    *param_4 = '\x01';
  }
  else {
    do {
      uVar4 = game_83c31e10(0,psVar7[8],psVar7[9],-0x7c322fc0);
      iVar6 = uVar4 * 0x14;
      if (uVar4 == 0xffff) {
        uVar4 = game_83c31e10(0,psVar7[8],psVar7[9],-0x7c341840);
        iVar6 = uVar4 * 0x14;
        psVar7 = (short *)(&DAT_83cbe7c0 + iVar6);
        if (uVar4 == 0xffff) {
          return 0;
        }
        (&DAT_83cc4b20)[uVar3 * 2] = *(undefined2 *)(&DAT_83cbe7c4 + iVar6);
        (&DAT_83cc4b22)[uVar3 * 2] = *(undefined2 *)(&DAT_83cbe7c6 + iVar6);
        sVar5 = *param_1;
      }
      else {
        psVar7 = (short *)(&DAT_83cdd040 + iVar6);
        (&DAT_83cc4b20)[uVar3 * 2] = *(undefined2 *)(&DAT_83cdd044 + iVar6);
        (&DAT_83cc4b22)[uVar3 * 2] = *(undefined2 *)(&DAT_83cdd046 + iVar6);
        sVar5 = *param_1;
      }
      uVar3 = uVar3 + 1 & 0xffff;
    } while ((sVar5 != *psVar7) || (param_1[1] != psVar7[1]));
    if (uVar8 < 2) {
      uVar8 = 2;
    }
    if (10 < uVar8) {
      uVar8 = 10;
    }
    uVar4 = uVar3 - 1 & 0xffff;
    uVar3 = uVar4;
    do {
      iVar6 = uVar4 - uVar3;
      uVar1 = (&DAT_83cc4b20)[uVar3 * 2];
      (param_3 + iVar6 * 2)[1] = (&DAT_83cc4b22)[uVar3 * 2];
      param_3[iVar6 * 2] = uVar1;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1 & 0xffff;
    } while (iVar6 != uVar8 - 1);
    *param_4 = (uchar)iVar6;
  }
  return 1;
}
