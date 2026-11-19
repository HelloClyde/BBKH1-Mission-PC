#include "recovered.h"

uint game_83c0a8d4(uint param_1,ushort param_2,uchar param_3,short param_4,short param_5,
                 uchar param_6,uint param_7,ushort param_8,uint param_9,uint param_10,uchar param_11
                 ,uchar param_12,ushort param_13)

{
  int iVar1;
  uchar *puVar2;
  uint uVar3;
  int iVar4;

  uVar3 = 0;
  if (param_2 - 1 < 15000) {
    uVar3 = 0;
    iVar1 = 0;
    do {
      iVar4 = uVar3 * 0xe;
      uVar3 = uVar3 + 1 & 0xff;
      if ((uint)(ushort)(&DAT_83cdc910)[iVar4 + iVar1 * 0x10] == (uint)param_2) {
        return 0;
      }
      iVar1 = uVar3 << 1;
    } while (uVar3 < 0x14);
    uVar3 = 0;
    iVar1 = 0;
    do {
      if ((&DAT_83cdc910)[uVar3 * 0xe + iVar1 * 0x10] == 0) {
        if (0x13 < uVar3) {
          return 1;
        }
        iVar4 = uVar3 * 0x5c;
        puVar2 = &UNK_83cdc914 + iVar4;
        game_83c510d4(puVar2,(uchar *)param_1,0xc);
        iVar1 = game_83c676f0(&DAT_83c6a484,puVar2);
        if (iVar1 == 0) {
          (&UNK_83cdc914)[iVar4] = 0;
        }
        (&DAT_83cdc910)[uVar3 * 0x2e] = param_2;
        (&DAT_83cdc920)[iVar4] = param_6;
        (&UNK_83cdc923)[iVar4] = param_3;
        *(ushort *)(&DAT_83cdc92e + iVar4) = param_2;
        *(ushort *)(&DAT_83cdc93c + iVar4) = param_13;
        (&DAT_83cdc921)[iVar4] = 0;
        (&DAT_83cdc922)[iVar4] = 0;
        *(ushort *)(&UNK_83cdc912 + iVar4) = param_8;
        (&DAT_83cdc924)[iVar4] = 0;
        uVar3 = game_83c67e00();
        iVar1 = game_83c67de0((int)uVar3 % 100);
        (&DAT_83cdc935)[iVar4] = param_12;
        *(short *)(&DAT_83cdc926 + iVar4) = (short)iVar1 + 0x14;
        (&DAT_83cdc934)[iVar4] = param_11;
        *(short *)(&DAT_83cdc930 + iVar4) = param_4;
        *(short *)(&DAT_83cdc932 + iVar4) = param_5;
        game_83c2c598((int)param_4,param_5,(short *)(&DAT_83cdc92a + iVar4),
                     (short *)(&DAT_83cdc92c + iVar4));
        uVar3 = game_83c2dd50(*(short *)(&DAT_83cdc92e + iVar4));
        if (uVar3 == 0) {
          return 0;
        }
        *(undefined2 *)(&UNK_83cdc938 + iVar4) = *(undefined2 *)(uVar3 + 4);
        *(undefined2 *)(&UNK_83cdc93a + iVar4) = *(undefined2 *)(uVar3 + 6);
        game_83c2dbc4(param_4,param_5);
        iVar1 = game_83c23ca0('\x05',param_4,param_5,uVar3,(uint)puVar2);
        *(short *)(&UNK_83cdc928 + iVar4) = (short)iVar1;
        break;
      }
      uVar3 = uVar3 + 1 & 0xff;
      iVar1 = uVar3 << 1;
    } while (uVar3 < 0x14);
    uVar3 = 1;
  }
  return uVar3;
}
