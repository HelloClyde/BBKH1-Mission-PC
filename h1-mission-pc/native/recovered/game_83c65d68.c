#include "recovered.h"

uint game_83c65d68(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  ulonglong uVar7;
  ulonglong uVar8;

  uVar5 = param_2 & 0x3fffffff | 0x3fe00000;
  uVar7 = game_83c68d48(param_1,uVar5,DAT_83c79188,DAT_83c7918c);
  uVar3 = (uint)(uVar7 >> 0x20);
  uVar1 = (uint)uVar7;
  uVar7 = game_83c68dc0(uVar1,uVar3,DAT_83c791e0,DAT_83c791e4);
  uVar7 = game_83c68ce0((uint)uVar7,(uint)(uVar7 >> 0x20),DAT_83c791e8,DAT_83c791ec);
  uVar7 = game_83c68dc0((uint)uVar7,(uint)(uVar7 >> 0x20),uVar1,uVar3);
  uVar7 = game_83c68ce0((uint)uVar7,(uint)(uVar7 >> 0x20),DAT_83c791f0,DAT_83c791f4);
  uVar7 = game_83c68dc0((uint)uVar7,(uint)(uVar7 >> 0x20),uVar1,uVar3);
  uVar7 = game_83c68ce0((uint)uVar7,(uint)(uVar7 >> 0x20),DAT_83c791f8,DAT_83c791fc);
  uVar6 = (uint)(uVar7 >> 0x20);
  uVar2 = (uint)uVar7;
  uVar7 = game_83c68dc0(param_1,uVar5,DAT_83c79160,DAT_83c79164);
  uVar4 = (uint)(uVar7 >> 0x20);
  uVar8 = game_83c68dc0((uint)uVar7,uVar4,uVar2,uVar6);
  uVar8 = game_83c68dc0((uint)uVar8,(uint)(uVar8 >> 0x20),uVar2,uVar6);
  uVar3 = DAT_83c791cc;
  uVar1 = DAT_83c791c8;
  uVar8 = game_83c68d48(DAT_83c791c8,DAT_83c791cc,(uint)uVar8,(uint)(uVar8 >> 0x20));
  uVar8 = game_83c68dc0(uVar2,uVar6,(uint)uVar8,(uint)(uVar8 >> 0x20));
  uVar6 = (uint)(uVar8 >> 0x20);
  uVar2 = (uint)uVar8;
  uVar7 = game_83c68dc0((uint)uVar7,uVar4,uVar2,uVar6);
  uVar7 = game_83c68dc0((uint)uVar7,(uint)(uVar7 >> 0x20),uVar2,uVar6);
  uVar7 = game_83c68d48(uVar1,uVar3,(uint)uVar7,(uint)(uVar7 >> 0x20));
  uVar7 = game_83c68dc0(uVar2,uVar6,(uint)uVar7,(uint)(uVar7 >> 0x20));
  uVar2 = (uint)uVar7;
  uVar6 = (int)(uVar7 >> 0x20) - ((int)(param_2 - uVar5) >> 1);
  uVar7 = game_83c68dc0(param_1,param_2,uVar2,uVar6);
  uVar8 = game_83c68dc0(DAT_83c79160,DAT_83c79164,uVar2,uVar6);
  uVar7 = game_83c68dc0((uint)uVar8,(uint)(uVar8 >> 0x20),(uint)uVar7,(uint)(uVar7 >> 0x20));
  uVar7 = game_83c68d48(uVar1,uVar3,(uint)uVar7,(uint)(uVar7 >> 0x20));
  uVar7 = game_83c68dc0((uint)uVar7,(uint)(uVar7 >> 0x20),uVar2,uVar6);
  return (uint)uVar7;
}
