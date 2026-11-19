#include "recovered.h"

uint game_83c2b780(ushort param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  uint argument0;

  puVar7 = &DAT_83c79af0;
  game_83c2b96c();
  DAT_83c79440 = 1;
  game_83c510ac((uchar *)&DAT_83c79af0,'\0',0x24);
  DAT_83c79b14 = (uchar *)0x0;
  DAT_83c79b18 = (uchar *)0x0;
  puVar1 = (undefined4 *)game_83c1d918((uint)param_1);
  if (puVar1 == (undefined4 *)0x0) {
    game_83c13910(0x83c6bb80,100,0);
    uVar3 = 0;
  }
  else {
    puVar2 = puVar1;
    do {
      uVar4 = puVar2[1];
      uVar5 = puVar2[2];
      uVar6 = puVar2[3];
      *puVar7 = *puVar2;
      puVar7[1] = uVar4;
      puVar7[2] = uVar5;
      puVar7[3] = uVar6;
      puVar2 = puVar2 + 4;
      puVar7 = puVar7 + 4;
    } while (puVar2 != puVar1 + 8);
    *puVar7 = *puVar2;
    argument0 = (uint)FIELD2(DAT_83c79af4,2) * (uint)DAT_83c79af8 * 4;
    uVar3 = 0;
    if (argument0 != 0) {
      DAT_83c79b14 = (uchar *)(*h1_gui->api_860)(argument0);
      uVar3 = 0;
      if (DAT_83c79b14 != (uchar *)0x0) {
        game_83c510d4(DAT_83c79b14,(uchar *)(puVar1 + 9),argument0);
        uVar3 = (uint)FIELD2(DAT_83c79afc,2) << 3;
        if (FIELD2(DAT_83c79afc,2) != 0) {
          DAT_83c79b18 = (uchar *)(*h1_gui->api_860)(uVar3);
          if (DAT_83c79b18 == (uchar *)0x0) {
            DAT_83c793ea = 2;
            return 0;
          }
          game_83c510d4(DAT_83c79b18,(uchar *)((int)puVar1 + DAT_83c79b04),uVar3);
        }
        uVar3 = (uint)(ushort)DAT_83c79b00 << 3;
        if ((ushort)DAT_83c79b00 != 0) {
          DAT_83c79b1c = (uchar *)(*h1_gui->api_860)(uVar3);
          if (DAT_83c79b1c == (uchar *)0x0) {
            return 0;
          }
          game_83c510d4(DAT_83c79b1c,(uchar *)((int)puVar1 + DAT_83c79b08),uVar3);
        }
        resource_release((uint)param_1);
        uVar3 = 1;
      }
    }
  }
  return uVar3;
}
