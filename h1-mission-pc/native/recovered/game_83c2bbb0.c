#include "recovered.h"

uint game_83c2bbb0(short param_1,short param_2)

{
  _Alignas(16) byte native_locals[56];
  ushort *puVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;



  uVar9 = 0;
  if ((ushort)DAT_83c79b00 != 0) {
    do {
      puVar1 = (ushort *)game_83c2dd50(*(short *)(uVar9 * 8 + DAT_83c79b1c + 4));
      if (puVar1 == (ushort *)0x0) {
        return 0;
      }
      iVar7 = uVar9 * 4;
      uVar8 = (uint)*(byte *)(iVar7 + DAT_83c79464);
      if (((byte *)(iVar7 + DAT_83c79464))[1] == 0) {
        uVar8 = uVar8 + 1 & 0xff;
        uVar3 = game_83c1cfe0((uint)puVar1[4],(uint)puVar1[2],(uint)puVar1[3],1);
        if (uVar3 <= uVar8) {
          uVar8 = 0;
          *(char *)(iVar7 + DAT_83c79464 + 1) = (char)puVar1[7];
        }
        if (*(char *)(iVar7 + DAT_83c79464 + 1) == '\0') {
          *(undefined1 *)(iVar7 + DAT_83c79464 + 1) = *(undefined1 *)((int)puVar1 + 0xf);
        }
        *(char *)(iVar7 + DAT_83c79464) = (char)uVar8;
      }
      psVar2 = (short *)(uVar9 * 8 + DAT_83c79b1c);
      game_83c2c598((int)*psVar2,psVar2[1],(short *)&(*(ushort *)(native_locals+0)),(short *)(*(ushort (*)[3])(native_locals+2)));
      iVar4 = (((uint)(*(ushort *)(native_locals+0)) - (int)param_1) - (uint)*puVar1) + -0x10;
      iVar5 = iVar4 * 0x10000;
      iVar6 = iVar5 >> 0x10;
      iVar7 = (((uint)(*(ushort (*)[3])(native_locals+2))[0] - (int)param_2) - (uint)puVar1[1]) + -8;
      (*(ushort *)(native_locals+0)) = (ushort)iVar4;
      (*(ushort (*)[3])(native_locals+2))[0] = (ushort)iVar7;
      if (iVar6 < 0x1e1) {
        iVar7 = iVar7 * 0x10000;
        iVar4 = iVar7 >> 0x10;
        if (((iVar4 < 0x111) && (-1 < (int)(iVar6 + (uint)puVar1[2]))) &&
           (-1 < (int)(iVar4 + (uint)puVar1[3]))) {
          game_83c1c9b0((uint)puVar1[4],puVar1[2],puVar1[3],uVar8,(short)((uint)iVar5 >> 0x10),
                       (short)((uint)iVar7 >> 0x10),DAT_83c7949c,1);
        }
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < (ushort)DAT_83c79b00);
  }
  return 0;
}
