#include "recovered.h"

uint game_83c2de94(void)

{
  _Alignas(16) byte native_locals[48];
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined2 *puVar6;
  int iVar7;
  undefined *puVar8;



  DAT_83c793b8 = (*h1_gui->api_860)((uint)FIELD2(DAT_83c79afc,2) << 2);
  uVar2 = 0;
  if (DAT_83c793b8 != 0) {
    iVar7 = 0;
    if (FIELD2(DAT_83c79afc,2) != 0) {
      do {
        iVar5 = iVar7 * 8;
        uVar2 = game_83c2dd50(*(short *)(iVar5 + DAT_83c79b18 + 4));
        iVar4 = iVar7 * 4;
        if (uVar2 == 0) {
          return 0;
        }
        iVar3 = iVar5 + DAT_83c79b18;
        puVar1 = (undefined1 *)(iVar4 + DAT_83c793b8);
        *(undefined2 *)(puVar1 + 2) = *(undefined2 *)(iVar3 + 4);
        *puVar1 = *(undefined1 *)(iVar3 + 6);
        if (*(char *)(uVar2 + 0x10) == '\x01') {
          *(undefined1 *)(iVar4 + DAT_83c793b8 + 1) = 0xff;
        }
        else {
          *(undefined1 *)(iVar4 + DAT_83c793b8 + 1) = *(undefined1 *)(iVar5 + DAT_83c79b18 + 7);
        }
        game_83c23ca0('\x01',*(ushort *)(iVar5 + DAT_83c79b18),((ushort *)(iVar5 + DAT_83c79b18))[1],
                     uVar2,DAT_83c793b8 + iVar4);
        iVar7 = (iVar7 + 1) * 0x10000 >> 0x10;
      } while (iVar7 < (int)(uint)FIELD2(DAT_83c79afc,2));
    }
    puVar1 = &DAT_83cc66a8;
    iVar7 = 0;
    puVar6 = (undefined2 *)&UNK_83cc66cc;
    do {
      if (puVar6[3] != 0) {
        uVar2 = game_83c2dd50(puVar6[3]);
        if (uVar2 == 0) {
          return 0;
        }
        game_83c2c240(puVar6[1],puVar6[2],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
        game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
        iVar4 = game_83c23ca0('\x02',(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],uVar2,(uint)puVar1);
        *puVar6 = (short)iVar4;
      }
      iVar7 = (iVar7 + 1) * 0x10000 >> 0x10;
      puVar6 = puVar6 + 0x3ec;
      puVar1 = puVar1 + 0x7d8;
    } while (iVar7 < 5);
    puVar8 = &UNK_83cdc914;
    iVar7 = 0;
    puVar6 = (undefined2 *)&UNK_83cdc928;
    do {
      if (puVar6[-0xc] != 0) {
        uVar2 = game_83c2dd50(puVar6[3]);
        if (uVar2 == 0) {
          return 0;
        }
        game_83c2c240(puVar6[1],puVar6[2],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
        game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
        iVar4 = game_83c23ca0('\x05',(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],uVar2,(uint)puVar8);
        *puVar6 = (short)iVar4;
      }
      iVar7 = (iVar7 + 1) * 0x10000 >> 0x10;
      puVar6 = puVar6 + 0x2e;
      puVar8 = puVar8 + 0x5c;
    } while (iVar7 < 0x14);
    puVar8 = &DAT_83caa9dc;
    iVar7 = 0;
    puVar6 = (undefined2 *)&DAT_83caa9ee;
    do {
      if (puVar6[-0x1f] != 0) {
        uVar2 = game_83c2dd50(puVar6[3]);
        if (uVar2 == 0) {
          return 0;
        }
        game_83c2c240(puVar6[1],puVar6[2],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
        game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
        iVar4 = game_83c23ca0('\x06',(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],uVar2,(uint)puVar8);
        *puVar6 = (short)iVar4;
      }
      iVar7 = (iVar7 + 1) * 0x10000 >> 0x10;
      puVar6 = puVar6 + 0xd4;
      puVar8 = puVar8 + 0x1a8;
    } while (iVar7 < 0x32);
    uVar2 = 1;
  }
  return uVar2;
}
