#include "recovered.h"

ulonglong game_83c62800(int param_1,uint param_2)

{
  _Alignas(16) byte native_locals[96];
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong uVar18;







  uVar9 = param_2 & 0x1fffff | 0x3fe00000;
  iVar8 = ((int)(param_2 & 0x1fffff) >> 0xe) * 8;
  uVar10 = *(uint *)(&DAT_83c78430 + iVar8);
  uVar11 = *(uint *)(&DAT_83c78434 + iVar8);
  if (0x7fdfffff < param_2 - 0x100000) {
    if ((int)param_2 < 0x7ff00001) {
      if (0xfffff < (int)param_2) {
        if (param_1 == 0) {
          return CONCAT44(param_2,param_1);
        }
        return CONCAT44(DAT_83c791d4,DAT_83c791d0);
      }
      uVar9 = game_83c69380(param_1,param_2,0,0);
      if (uVar9 == 0) {
        return CONCAT44(param_2,param_1);
      }
      if (-1 < (int)param_2) {
        uVar12 = game_83c68dc0(param_1,param_2,DAT_83c78830,DAT_83c78834);
        uVar12 = game_83c62800((int)uVar12,(uint)(uVar12 >> 0x20));
        uVar13 = CONCAT44(DAT_83c7883c,DAT_83c78838);
        goto LAB_83c62b80;
      }
    }
    return CONCAT44(DAT_83c791d4,DAT_83c791d0);
  }
  uVar12 = game_83c68dc0(uVar10,uVar11,param_1,uVar9);
  uVar12 = game_83c68dc0(uVar10,uVar11,(uint)uVar12,(uint)(uVar12 >> 0x20));
  uVar12 = game_83c68d48(DAT_83c79188,DAT_83c7918c,(uint)uVar12,(uint)(uVar12 >> 0x20));
  uVar2 = (uint)(uVar12 >> 0x20);
  uVar1 = (uint)uVar12;
  uVar12 = game_83c68dc0(uVar1,uVar2,DAT_83c79198,DAT_83c7919c);
  uVar12 = game_83c68ce0((uint)uVar12,(uint)(uVar12 >> 0x20),DAT_83c791a0,DAT_83c791a4);
  uVar12 = game_83c68dc0(uVar1,uVar2,(uint)uVar12,(uint)(uVar12 >> 0x20));
  uVar12 = game_83c68ce0((uint)uVar12,(uint)(uVar12 >> 0x20),DAT_83c791a8,DAT_83c791ac);
  uVar12 = game_83c68dc0(uVar1,uVar2,(uint)uVar12,(uint)(uVar12 >> 0x20));
  uVar12 = game_83c68ce0((uint)uVar12,(uint)(uVar12 >> 0x20),DAT_83c791b0,DAT_83c791b4);
  uVar12 = game_83c68dc0(uVar10,uVar11,(uint)uVar12,(uint)(uVar12 >> 0x20));
  uVar3 = (uint)(uVar12 >> 0x20);
  uVar1 = ((int)(param_2 & 0x7fe00000) >> 1) + 0x20000000;
  uVar13 = game_83c68dc0((uint)uVar12,uVar3,param_1,uVar9);
  uVar11 = DAT_83c791bc;
  uVar10 = DAT_83c791b8;
  uVar4 = (uint)(uVar13 >> 0x20);
  uVar2 = (uint)uVar13;
  uVar13 = game_83c68ce0(uVar2,uVar4,DAT_83c791b8,DAT_83c791bc);
  uVar13 = game_83c68d48((uint)uVar13,(uint)(uVar13 >> 0x20),uVar10,uVar11);
  uVar12 = game_83c68dc0((uint)uVar12,uVar3,DAT_83c79160,DAT_83c79164);
  (*(uint *)(native_locals+8)) = (uint)uVar13;
  (*(uint *)(native_locals+12)) = (uint)(uVar13 >> 0x20);
  uVar13 = game_83c68dc0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
  uVar13 = game_83c68d48(param_1,uVar9,(uint)uVar13,(uint)(uVar13 >> 0x20));
  uVar14 = game_83c68d48(uVar2,uVar4,(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
  uVar15 = game_83c68ce0(uVar2,uVar4,(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
  uVar14 = game_83c68dc0((uint)uVar14,(uint)(uVar14 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
  uVar13 = game_83c68d48((uint)uVar13,(uint)(uVar13 >> 0x20),(uint)uVar14,(uint)(uVar14 >> 0x20));
  uVar12 = game_83c68dc0((uint)uVar12,(uint)(uVar12 >> 0x20),(uint)uVar13,(uint)(uVar13 >> 0x20));
  uVar11 = (uint)(uVar12 >> 0x20);
  uVar13 = game_83c68ce0(uVar2,uVar4,(uint)uVar12,uVar11);
  uVar3 = (uint)(uVar13 >> 0x20);
  uVar10 = (uint)uVar13;
  uVar14 = game_83c68d48(uVar2,uVar4,uVar10,uVar3);
  uVar12 = game_83c68ce0((uint)uVar14,(uint)(uVar14 >> 0x20),(uint)uVar12,uVar11);
  uVar2 = (uint)(uVar12 >> 0x20);
  uVar14 = game_83c68dc0((uint)uVar12,uVar2,DAT_83c791c0,DAT_83c791c4);
  uVar14 = game_83c68ce0(uVar10,uVar3,(uint)uVar14,(uint)(uVar14 >> 0x20));
  uVar11 = game_83c69380(uVar10,uVar3,(uint)uVar14,(uint)(uVar14 >> 0x20));
  if (uVar11 == 0) {
    uVar12 = (ulonglong)uVar1 << 0x20;
  }
  else {
    uVar12 = game_83c68dc0((uint)uVar12,uVar2,DAT_83c791c8,DAT_83c791cc);
    uVar14 = game_83c68ce0(uVar10,uVar3,(uint)uVar12,(uint)(uVar12 >> 0x20));
    uVar2 = DAT_83c79194;
    uVar11 = DAT_83c79190;
    uVar12 = game_83c68dc0(uVar10,uVar3,DAT_83c79190,DAT_83c79194);
    uVar4 = (uint)(uVar12 >> 0x20);
    uVar15 = game_83c68d48(uVar10,uVar3,(uint)uVar12,uVar4);
    uVar12 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar12,uVar4);
    uVar5 = (uint)(uVar12 >> 0x20);
    uVar4 = (uint)uVar12;
    uVar12 = game_83c68d48(uVar10,uVar3,uVar4,uVar5);
    (*(uint *)(native_locals+0)) = (uint)uVar14;
    (*(uint *)(native_locals+4)) = (uint)(uVar14 >> 0x20);
    uVar15 = game_83c68dc0((*(uint *)(native_locals+0)),(*(uint *)(native_locals+4)),uVar11,uVar2);
    uVar11 = (uint)(uVar15 >> 0x20);
    uVar16 = game_83c68d48((*(uint *)(native_locals+0)),(*(uint *)(native_locals+4)),(uint)uVar15,uVar11);
    uVar15 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar15,uVar11);
    uVar2 = (uint)(uVar15 >> 0x20);
    uVar11 = (uint)uVar15;
    uVar15 = game_83c68d48((*(uint *)(native_locals+0)),(*(uint *)(native_locals+4)),uVar11,uVar2);
    uVar6 = (uint)(uVar15 >> 0x20);
    uVar16 = game_83c68dc0(uVar10,uVar3,(*(uint *)(native_locals+0)),(*(uint *)(native_locals+4)));
    uVar7 = (uint)(uVar16 >> 0x20);
    uVar17 = game_83c68dc0(uVar4,uVar5,uVar11,uVar2);
    uVar17 = game_83c68d48((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar16,uVar7);
    uVar18 = game_83c68dc0(uVar4,uVar5,(uint)uVar15,uVar6);
    uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    (*(uint *)(native_locals+32)) = (uint)uVar12;
    (*(uint *)(native_locals+36)) = (uint)(uVar12 >> 0x20);
    uVar12 = game_83c68dc0((*(uint *)(native_locals+32)),(*(uint *)(native_locals+36)),uVar11,uVar2);
    uVar12 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar12,(uint)(uVar12 >> 0x20));
    uVar15 = game_83c68dc0((*(uint *)(native_locals+32)),(*(uint *)(native_locals+36)),(uint)uVar15,uVar6);
    uVar12 = game_83c68ce0((uint)uVar12,(uint)(uVar12 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
    uVar15 = game_83c68d48((uint)uVar16,uVar7,param_1,uVar9);
    uVar12 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar12,(uint)(uVar12 >> 0x20));
    uVar9 = game_83c695c0((uint)uVar12,(uint)(uVar12 >> 0x20),0,0);
    uVar12 = (ulonglong)uVar1 << 0x20;
    if ((int)uVar9 < 0) {
      uVar9 = game_83c694a0((*(uint *)(native_locals+0)),(*(uint *)(native_locals+4)),uVar10,uVar3);
      if ((int)uVar9 < 1) goto LAB_83c62b80;
    }
    else {
      uVar9 = game_83c695c0((*(uint *)(native_locals+0)),(*(uint *)(native_locals+4)),uVar10,uVar3);
      if (-1 < (int)uVar9) goto LAB_83c62b80;
    }
    uVar13 = uVar14;
  }
LAB_83c62b80:
  uVar12 = game_83c68dc0((uint)uVar13,(uint)(uVar13 >> 0x20),(uint)uVar12,(uint)(uVar12 >> 0x20));
  return uVar12;
}
