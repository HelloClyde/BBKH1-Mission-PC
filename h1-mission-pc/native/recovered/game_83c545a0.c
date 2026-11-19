#include "recovered.h"

ulonglong game_83c545a0(int param_1,uint param_2,int param_3,uint param_4)

{
  _Alignas(16) byte native_locals[168];
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  int iVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  ulonglong uVar20;

















  if ((((param_4 & 0x7ff00000) == 0x7ff00000) &&
      (uVar1 = param_3, uVar5 = param_4, (param_4 & 0xfffff) != 0 || param_3 != 0)) ||
     (((param_2 & 0x7ff00000) == 0x7ff00000 &&
      (uVar1 = param_1, uVar5 = param_2, (param_2 & 0xfffff) != 0 || param_1 != 0)))) {
    uVar16 = game_83c68ce0(uVar1,uVar5,uVar1,uVar5);
    return uVar16;
  }
  if (param_2 == 0) {
    if (param_1 == 0) {
      if (-1 < (int)param_4) {
        return CONCAT44(DAT_83c782b4,DAT_83c782b0);
      }
      goto LAB_83c54664;
    }
  }
  else if ((param_2 == 0x80000000) && (param_1 == 0)) {
    if (-1 < (int)param_4) goto LAB_83c62448;
    goto LAB_83c54898;
  }
  uVar1 = game_83c69380(param_3,param_4,DAT_83c782b0,DAT_83c782b4);
  if (uVar1 == 0) {
    if ((int)param_2 < 0) {
LAB_83c546c4:
      return CONCAT44(DAT_83c782fc,DAT_83c782f8);
    }
LAB_83c546ac:
    return CONCAT44(DAT_83c782ec,DAT_83c782e8);
  }
  if (param_4 == 0x7ff00000) {
    if (param_3 == 0) {
      if (param_2 == 0x7ff00000) {
        if (param_1 == 0) {
          return CONCAT44(DAT_83c78304,DAT_83c78300);
        }
      }
      else {
        if (param_2 != 0xfff00000) {
          if (-1 < (int)param_2) {
            return CONCAT44(DAT_83c782b4,DAT_83c782b0);
          }
LAB_83c62448:
          return CONCAT44(DAT_83c782bc,DAT_83c782b8);
        }
        if (param_1 == 0) {
          return CONCAT44(DAT_83c78314,DAT_83c78310);
        }
      }
    }
  }
  else if ((param_4 == 0xfff00000) && (param_3 == 0)) {
    if (param_2 == 0x7ff00000) {
      if (param_1 == 0) {
        return CONCAT44(DAT_83c7831c,DAT_83c78318);
      }
    }
    else {
      if (param_2 != 0xfff00000) {
        if ((int)param_2 < 0) goto LAB_83c54898;
        goto LAB_83c54664;
      }
      if (param_1 == 0) {
        return CONCAT44(DAT_83c7832c,DAT_83c78328);
      }
    }
  }
  if (param_2 == 0x7ff00000) {
    if (param_1 == 0) goto LAB_83c546ac;
  }
  else if ((param_2 == 0xfff00000) && (param_1 == 0)) goto LAB_83c546c4;
  uVar1 = game_83c695c0(param_3,param_4,DAT_83c782b0,DAT_83c782b4);
  uVar16 = CONCAT44(param_4,param_3);
  if ((int)uVar1 < 0) {
    uVar16 = game_83c698b0(param_3,param_4);
  }
  uVar3 = (uint)(uVar16 >> 0x20);
  uVar5 = (uint)uVar16;
  uVar1 = game_83c695c0(param_1,param_2,DAT_83c782b0,DAT_83c782b4);
  uVar15 = CONCAT44(param_2,param_1);
  if ((int)uVar1 < 0) {
    uVar15 = game_83c698b0(param_1,param_2);
  }
  uVar4 = DAT_83c783fc;
  uVar1 = DAT_83c783f8;
  uVar6 = (uint)(uVar15 >> 0x20);
  uVar11 = (uint)uVar15;
  iVar10 = (param_2 & 0x7ff00000) - (param_4 & 0x7ff00000);
  if (0x38fffff < iVar10) {
    uVar1 = game_83c694a0(param_1,param_2,DAT_83c782b0,DAT_83c782b4);
    if ((int)uVar1 < 1) goto LAB_83c546c4;
    goto LAB_83c546ac;
  }
  if (iVar10 < -0x38fffff) {
    uVar1 = game_83c694a0(param_3,param_4,DAT_83c782b0,DAT_83c782b4);
    if ((int)uVar1 < 1) {
      uVar1 = game_83c694a0(param_1,param_2,DAT_83c782b0,DAT_83c782b4);
      if ((int)uVar1 < 1) {
LAB_83c54898:
        return CONCAT44(DAT_83c782e4,DAT_83c782e0);
      }
LAB_83c54664:
      return CONCAT44(DAT_83c782d4,DAT_83c782d0);
    }
    uVar15 = game_83c69150(uVar11,uVar6,uVar5,uVar3);
    uVar4 = (uint)(uVar15 >> 0x20);
    uVar1 = game_83c695c0((uint)uVar15,uVar4,DAT_83c78400,DAT_83c78404);
    if ((int)uVar1 < 0) {
      uVar16 = game_83c62514(uVar5,uVar3,uVar11,uVar6,param_1,param_2,(uint)uVar15,uVar4);
      return uVar16;
    }
    goto LAB_83c54824;
  }
  uVar2 = game_83c695c0(uVar5,uVar3,DAT_83c783f8,DAT_83c783fc);
  if (((int)uVar2 < 0) || (uVar1 = game_83c695c0(uVar11,uVar6,uVar1,uVar4), (int)uVar1 < 0)) {
    uVar4 = DAT_83c783f4;
    uVar1 = DAT_83c783f0;
    uVar16 = game_83c68dc0(uVar5,uVar3,DAT_83c783f0,DAT_83c783f4);
    uVar15 = game_83c68dc0(uVar11,uVar6,uVar1,uVar4);
  }
  uVar3 = (uint)(uVar15 >> 0x20);
  uVar5 = (uint)uVar15;
  uVar11 = (uint)(uVar16 >> 0x20);
  uVar4 = (uint)uVar16;
  uVar1 = game_83c695c0(uVar5,uVar3,uVar4,uVar11);
  if ((int)uVar1 < 0) {
    uVar15 = game_83c69150(uVar5,uVar3,uVar4,uVar11);
    uVar18 = game_83c68dc0(uVar4,uVar11,DAT_83c79190,DAT_83c79194);
    uVar1 = (uint)(uVar18 >> 0x20);
    uVar17 = game_83c68d48(uVar4,uVar11,(uint)uVar18,uVar1);
    uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar1);
    uVar2 = (uint)(uVar18 >> 0x20);
    uVar1 = (uint)uVar18;
    uVar18 = game_83c68d48(uVar4,uVar11,uVar1,uVar2);
    FIELD4((*(undefined8 *)(native_locals+0)),0) = (uint)uVar15;
    FIELD4((*(undefined8 *)(native_locals+0)),4) = (uint)(uVar15 >> 0x20);
    uVar17 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
    uVar6 = (uint)(uVar17 >> 0x20);
    uVar19 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar17,uVar6);
    uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
    uVar7 = (uint)(uVar17 >> 0x20);
    uVar6 = (uint)uVar17;
    uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar6,uVar7);
    uVar19 = game_83c68dc0(uVar4,uVar11,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
    uVar20 = game_83c68dc0(uVar1,uVar2,uVar6,uVar7);
    (*(uint *)(native_locals+16)) = (uint)uVar19;
    (*(uint *)(native_locals+20)) = (uint)(uVar19 >> 0x20);
    uVar19 = game_83c68d48((uint)uVar20,(uint)(uVar20 >> 0x20),(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
    (*(uint *)(native_locals+56)) = (uint)uVar17;
    (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
    uVar17 = game_83c68dc0(uVar1,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20));
    (*(uint *)(native_locals+48)) = (uint)uVar18;
    (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
    uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar7);
    uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20));
    uVar17 = game_83c68d48(uVar5,uVar3,(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
    (*(uint *)(native_locals+24)) = (uint)uVar18;
    (*(uint *)(native_locals+28)) = (uint)(uVar18 >> 0x20);
    uVar18 = game_83c68d48((uint)uVar17,(uint)(uVar17 >> 0x20),(*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)));
    (*(undefined8 *)(native_locals+0)) = uVar15;
  }
  else {
    uVar17 = game_83c69150(uVar4,uVar11,uVar5,uVar3);
    uVar16 = game_83c68dc0(uVar5,uVar3,DAT_83c79190,DAT_83c79194);
    uVar1 = (uint)(uVar16 >> 0x20);
    uVar18 = game_83c68d48(uVar5,uVar3,(uint)uVar16,uVar1);
    uVar16 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar16,uVar1);
    uVar2 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar16 = game_83c68d48(uVar5,uVar3,uVar1,uVar2);
    FIELD4((*(undefined8 *)(native_locals+0)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+0)),4) = (uint)(uVar17 >> 0x20);
    uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
    uVar6 = (uint)(uVar18 >> 0x20);
    uVar19 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar18,uVar6);
    uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar6);
    uVar7 = (uint)(uVar18 >> 0x20);
    uVar6 = (uint)uVar18;
    uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar6,uVar7);
    uVar19 = game_83c68dc0(uVar5,uVar3,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
    uVar20 = game_83c68dc0(uVar1,uVar2,uVar6,uVar7);
    (*(uint *)(native_locals+16)) = (uint)uVar19;
    (*(uint *)(native_locals+20)) = (uint)(uVar19 >> 0x20);
    uVar19 = game_83c68d48((uint)uVar20,(uint)(uVar20 >> 0x20),(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
    (*(uint *)(native_locals+56)) = (uint)uVar18;
    (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
    uVar18 = game_83c68dc0(uVar1,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    (*(uint *)(native_locals+48)) = (uint)uVar16;
    (*(uint *)(native_locals+52)) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar7);
    uVar16 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar18 = game_83c68d48(uVar4,uVar11,(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
    (*(uint *)(native_locals+24)) = (uint)uVar16;
    (*(uint *)(native_locals+28)) = (uint)(uVar16 >> 0x20);
    uVar18 = game_83c68d48((uint)uVar18,(uint)(uVar18 >> 0x20),(*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)));
    uVar16 = uVar15;
    (*(undefined8 *)(native_locals+0)) = uVar17;
  }
  uVar16 = game_83c69150((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
  uVar1 = game_83c694a0(param_3,param_4,DAT_83c782b0,DAT_83c782b4);
  (*(uint *)(native_locals+8)) = (uint)uVar16;
  (*(uint *)(native_locals+12)) = (uint)(uVar16 >> 0x20);
  if ((int)uVar1 < 1) {
    uVar1 = game_83c695c0(uVar4,uVar11,uVar5,uVar3);
    if ((int)uVar1 < 0) {
      uVar1 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c782c8,DAT_83c782cc);
      if ((int)uVar1 < 0) {
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        uVar5 = (uint)(uVar15 >> 0x20);
        uVar1 = (uint)uVar15;
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar1,uVar5);
        uVar18 = game_83c68dc0(uVar1,uVar5,DAT_83c78240,DAT_83c78244);
        uVar18 = game_83c68ce0(DAT_83c78238,DAT_83c7823c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78230,DAT_83c78234,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78228,DAT_83c7822c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78220,DAT_83c78224,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78218,DAT_83c7821c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar5 = DAT_83c782ec;
        uVar1 = DAT_83c782e8;
        uVar15 = CONCAT44(DAT_83c782ec,DAT_83c782e8);
        uVar17 = game_83c68ce0(DAT_83c782e8,DAT_83c782ec,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        uVar3 = game_83c695c0(uVar1,uVar5,0,0);
        if ((int)uVar3 < 0) {
          uVar15 = game_83c698b0(uVar1,uVar5);
        }
        uVar3 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),0,0);
        uVar19 = (*(undefined8 *)(native_locals+0));
        if ((int)uVar3 < 0) {
          uVar19 = game_83c698b0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        }
        uVar3 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20)
                            );
        (*(uint *)(native_locals+40)) = (uint)uVar17;
        (*(uint *)(native_locals+44)) = (uint)(uVar17 >> 0x20);
        if ((int)uVar3 < 1) {
          uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
          uVar3 = uVar1;
          uVar4 = uVar5;
        }
        else {
          uVar15 = game_83c68d48(uVar1,uVar5,(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
          uVar3 = (uint)(*(undefined8 *)(native_locals+0));
          uVar4 = FIELD4((*(undefined8 *)(native_locals+0)),4);
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
        uVar15 = game_83c68ce0(DAT_83c782f0,DAT_83c782f4,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar4 = DAT_83c78344;
        uVar3 = DAT_83c78340;
        uVar11 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68d48((uint)uVar18,uVar11,DAT_83c78340,DAT_83c78344);
        uVar15 = game_83c68ce0((*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)),(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,uVar11,uVar3,uVar4);
        uVar18 = game_83c68ce0((*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)),(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar3 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20)
                            );
        if (uVar3 == 0) goto LAB_83c54824;
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
        uVar3 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar15,uVar3);
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
        uVar11 = (uint)(uVar15 >> 0x20);
        uVar4 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar11);
        game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar11);
        (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68dc0(uVar4,uVar11,uVar4,uVar11);
        uVar18 = game_83c68dc0(uVar4,uVar11,uVar3,(*(uint *)(native_locals+52)));
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68ce0((uint)uVar18,uVar4,(uint)uVar18,uVar4);
        uVar11 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar11);
        uVar6 = (uint)(uVar15 >> 0x20);
        uVar4 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar6);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,uVar11);
        uVar18 = game_83c68dc0(uVar3,(*(uint *)(native_locals+52)),uVar3,(*(uint *)(native_locals+52)));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68ce0((uint)uVar18,uVar3,(uint)uVar18,uVar3);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar3 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68ce0(uVar4,uVar6,(uint)uVar15,uVar3);
        uVar7 = (uint)(uVar18 >> 0x20);
        uVar11 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar4,uVar6,uVar11,uVar7);
        uVar17 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
        uVar15 = game_83c68dc0(uVar11,uVar7,DAT_83c782a8,DAT_83c782ac);
        uVar15 = game_83c68ce0(DAT_83c782a0,DAT_83c782a4,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78298,DAT_83c7829c,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78290,DAT_83c78294,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78288,DAT_83c7828c,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar4 = DAT_83c7827c;
        uVar3 = DAT_83c78278;
        uVar8 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar18 = CONCAT44(DAT_83c7827c,DAT_83c78278);
        uVar19 = game_83c68ce0(DAT_83c78278,DAT_83c7827c,uVar6,uVar8);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar8,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar8);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar8,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78280,DAT_83c78284);
          uVar3 = DAT_83c782b0;
          uVar4 = DAT_83c782b4;
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar8);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c782b0,DAT_83c782b4);
          uVar3 = DAT_83c78280;
          uVar4 = DAT_83c78284;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar19 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar19 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar19 >> 0x20);
        uVar20 = game_83c68d48(uVar3,uVar2,(uint)uVar19,uVar6);
        uVar19 = game_83c68ce0((uint)uVar20,(uint)(uVar20 >> 0x20),(uint)uVar19,uVar6);
        uVar9 = (uint)(uVar19 >> 0x20);
        uVar6 = (uint)uVar19;
        uVar19 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar20 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar19;
        (*(uint *)(native_locals+60)) = (uint)(uVar19 >> 0x20);
        uVar19 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar20;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar20 >> 0x20);
        uVar19 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar19 >> 0x20);
        uVar4 = (uint)uVar19;
        uVar19 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar6);
        uVar19 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar19,
                              (uint)(uVar19 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        (*(uint *)(native_locals+24)) = (uint)uVar17;
        (*(uint *)(native_locals+28)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7826c;
        uVar3 = DAT_83c78268;
        uVar18 = CONCAT44(DAT_83c7826c,DAT_83c78268);
        uVar19 = game_83c68ce0(DAT_83c78268,DAT_83c7826c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78270,DAT_83c78274);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78270;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78274;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7825c;
        uVar3 = DAT_83c78258;
        uVar18 = CONCAT44(DAT_83c7825c,DAT_83c78258);
        uVar19 = game_83c68ce0(DAT_83c78258,DAT_83c7825c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78260,DAT_83c78264);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78260;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78264;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7824c;
        uVar3 = DAT_83c78248;
        uVar18 = CONCAT44(DAT_83c7824c,DAT_83c78248);
        uVar19 = game_83c68ce0(DAT_83c78248,DAT_83c7824c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78250,DAT_83c78254);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78250;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78254;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar11 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68ce0(uVar4,uVar8,(uint)uVar15,uVar11);
        uVar6 = (uint)(uVar18 >> 0x20);
        uVar3 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar4,uVar8,uVar3,uVar6);
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
        uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar2 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar2);
        uVar17 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
        uVar11 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar6,(uint)uVar17,uVar11);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar11);
        uVar7 = (uint)(uVar17 >> 0x20);
        uVar11 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar6,uVar11,uVar7);
        uVar19 = game_83c68dc0(uVar4,uVar2,uVar11,uVar7);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar11,uVar7);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar11 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar11);
        uVar2 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar2);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),uVar3,uVar6);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar11 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar2,(uint)uVar18,uVar11);
        uVar6 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar2,uVar3,uVar6);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
        uVar19 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar3,uVar6);
        uVar4 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),0,0);
        uVar18 = (*(undefined8 *)(native_locals+0));
        if ((int)uVar4 < 0) {
          uVar18 = game_83c698b0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        }
        uVar4 = game_83c695c0(uVar3,uVar6,0,0);
        if ((int)uVar4 < 0) {
          uVar15 = game_83c698b0(uVar3,uVar6);
        }
        uVar4 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar4 < 1) {
          uVar16 = game_83c68d48(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4))
          ;
          uVar15 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        }
        else {
          uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar6);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4))
          ;
          uVar17 = uVar16;
        }
        uVar16 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        (*(uint *)(native_locals+40)) = (uint)uVar16;
        (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
        uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar11 = (uint)(uVar16 >> 0x20);
        uVar3 = (uint)uVar16;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar11);
        uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar17 = game_83c68ce0(uVar1,uVar5,uVar3,uVar11);
        uVar4 = game_83c695c0(uVar1,uVar5,0,0);
        uVar15 = CONCAT44(uVar5,uVar1);
        if ((int)uVar4 < 0) {
          uVar15 = game_83c698b0(uVar1,uVar5);
        }
        uVar4 = game_83c695c0(uVar3,uVar11,0,0);
        if ((int)uVar4 < 0) {
          uVar16 = game_83c698b0(uVar3,uVar11);
        }
        uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
        if ((int)uVar4 < 1) {
          uVar16 = game_83c68d48(uVar3,uVar11,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar5);
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782f0,DAT_83c782f4);
        }
        else {
          uVar16 = game_83c68d48(uVar1,uVar5,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar11);
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c782f0;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c782f4;
        }
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar16;
        (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
        uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar16,(uint)(uVar16 >> 0x20));
        (*(undefined8 *)(native_locals+72)) = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar12 = DAT_83c78360;
        uVar13 = DAT_83c78364;
        goto LAB_83c57e9c;
      }
      uVar15 = game_83c68dc0(DAT_83c783e0,DAT_83c783e4,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
      uVar5 = DAT_83c783ec;
      uVar1 = DAT_83c783e8;
      uVar15 = game_83c68ce0(DAT_83c783e8,DAT_83c783ec,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
      uVar1 = game_83c697d0((uint)uVar15,(uint)(uVar15 >> 0x20));
      iVar14 = uVar1 - 0x10;
      iVar10 = iVar14 * 0x38;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),*(uint *)(&DAT_83c6d4e0 + iVar10),
                            *(uint *)(&DAT_83c6d4e4 + iVar10));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68dc0(uVar1,uVar5,*(uint *)(&DAT_83c6d510 + iVar10),
                            *(uint *)(&DAT_83c6d514 + iVar10));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d508 + iVar10),*(uint *)(&DAT_83c6d50c + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d500 + iVar10),*(uint *)(&DAT_83c6d504 + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d4f8 + iVar10),*(uint *)(&DAT_83c6d4fc + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d4f0 + iVar10),*(uint *)(&DAT_83c6d4f4 + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar18 = game_83c68ce0(DAT_83c782f0,DAT_83c782f4,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar15 = game_83c68ce0(DAT_83c782e8,DAT_83c782ec,*(uint *)(&DAT_83c6d4e8 + iVar10),
                            *(uint *)(&DAT_83c6d4ec + iVar10));
      uVar1 = DAT_83c78398;
      uVar5 = DAT_83c7839c;
      if (iVar14 < 0x70) {
        uVar1 = DAT_83c78390;
        uVar5 = DAT_83c78394;
      }
      uVar17 = game_83c68d48((uint)uVar18,uVar3,uVar1,uVar5);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar17,(uint)(uVar17 >> 0x20));
      uVar18 = game_83c68ce0((uint)uVar18,uVar3,uVar1,uVar5);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar1 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
      iVar14 = iVar14 * 0x80;
      if (uVar1 == 0) goto LAB_83c54824;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),*(uint *)(&DAT_83c70998 + iVar14),
                            *(uint *)(&DAT_83c7099c + iVar14));
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar1 = (uint)uVar18;
      uVar17 = game_83c68ce0(uVar1,uVar3,(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      uVar5 = game_83c695c0(uVar1,uVar3,0,0);
      uVar15 = uVar18;
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar1,uVar3);
      }
      uVar5 = game_83c695c0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),0,0);
      uVar19 = uVar16;
      if ((int)uVar5 < 0) {
        uVar19 = game_83c698b0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20));
      (*(uint *)(native_locals+16)) = (uint)uVar17;
      (*(uint *)(native_locals+20)) = (uint)(uVar17 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar15 = game_83c68d48((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
      }
      else {
        uVar15 = game_83c68d48(uVar1,uVar3,(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
        uVar18 = uVar16;
      }
      uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),*(uint *)(&DAT_83c70a10 + iVar14),
                            *(uint *)(&DAT_83c70a14 + iVar14));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c70a08 + iVar14),*(uint *)(&DAT_83c70a0c + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c70a00 + iVar14),*(uint *)(&DAT_83c70a04 + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c709f8 + iVar14),*(uint *)(&DAT_83c709fc + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c709f0 + iVar14),*(uint *)(&DAT_83c709f4 + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar3 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar4 = (uint)*(ulonglong *)(&DAT_83c709e0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709e4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709e0 + iVar14);
      uVar17 = game_83c68ce0(uVar4,uVar11,uVar1,uVar3);
      uVar5 = game_83c695c0(uVar4,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar4,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar3,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar3);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar3,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709e0 + iVar14),
                              *(uint *)(&DAT_83c709e4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709e8 + iVar14),
                              *(uint *)(&DAT_83c709ec + iVar14));
        uVar1 = DAT_83c782b0;
        uVar5 = DAT_83c782b4;
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709e0 + iVar14),*(uint *)(&DAT_83c709e4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar3);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782b0,DAT_83c782b4);
        uVar1 = *(uint *)(&DAT_83c709e8 + iVar14);
        uVar5 = *(uint *)(&DAT_83c709ec + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar5);
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar17 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,uVar5);
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
      uVar17 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar17 >> 0x20);
      uVar19 = game_83c68d48(uVar1,uVar4,(uint)uVar17,uVar3);
      uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar3);
      uVar6 = (uint)(uVar17 >> 0x20);
      uVar3 = (uint)uVar17;
      uVar17 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar19 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar17;
      (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
      uVar17 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
      uVar11 = (uint)(uVar17 >> 0x20);
      uVar5 = (uint)uVar17;
      uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,uVar3);
      uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      (*(uint *)(native_locals+24)) = (uint)uVar18;
      (*(uint *)(native_locals+28)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar3 = (uint)*(ulonglong *)(&DAT_83c709d0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709d4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709d0 + iVar14);
      uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
      uVar5 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709d0 + iVar14),
                              *(uint *)(&DAT_83c709d4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709d8 + iVar14),
                              *(uint *)(&DAT_83c709dc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709d0 + iVar14),*(uint *)(&DAT_83c709d4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709d8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709dc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
      uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
      uVar6 = (uint)(uVar18 >> 0x20);
      uVar3 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar3 = (uint)*(ulonglong *)(&DAT_83c709c0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709c4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709c0 + iVar14);
      uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
      uVar5 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709c0 + iVar14),
                              *(uint *)(&DAT_83c709c4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709c8 + iVar14),
                              *(uint *)(&DAT_83c709cc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709c0 + iVar14),*(uint *)(&DAT_83c709c4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709c8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709cc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
      uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
      uVar6 = (uint)(uVar18 >> 0x20);
      uVar3 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar3 = (uint)*(ulonglong *)(&DAT_83c709b0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709b4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709b0 + iVar14);
      uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
      uVar5 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709b0 + iVar14),
                              *(uint *)(&DAT_83c709b4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709b8 + iVar14),
                              *(uint *)(&DAT_83c709bc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709b0 + iVar14),*(uint *)(&DAT_83c709b4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709b8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709bc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
      uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
      uVar6 = (uint)(uVar18 >> 0x20);
      uVar3 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar3 = (uint)*(ulonglong *)(&DAT_83c709a0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709a4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709a0 + iVar14);
      uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
      uVar5 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709a0 + iVar14),
                              *(uint *)(&DAT_83c709a4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709a8 + iVar14),
                              *(uint *)(&DAT_83c709ac + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709a0 + iVar14),*(uint *)(&DAT_83c709a4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709a8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709ac + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar3 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar3);
      uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar17 = game_83c68ce0(DAT_83c782e8,DAT_83c782ec,uVar1,uVar3);
      uVar5 = game_83c695c0(DAT_83c782e8,DAT_83c782ec,0,0);
      uVar15 = CONCAT44(DAT_83c782ec,DAT_83c782e8);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(DAT_83c782e8,DAT_83c782ec);
      }
      uVar5 = game_83c695c0(uVar1,uVar3,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar3);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar18 >> 0x20);
      (*(undefined8 *)(native_locals+32)) = uVar17;
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar3,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782e8,DAT_83c782ec);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782f0,DAT_83c782f4);
      }
      else {
        uVar16 = game_83c68d48(DAT_83c782e8,DAT_83c782ec,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar3);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = DAT_83c782f0;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = DAT_83c782f4;
      }
    }
    else {
      uVar1 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c782c8,DAT_83c782cc);
      if ((int)uVar1 < 0) {
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        uVar5 = (uint)(uVar15 >> 0x20);
        uVar1 = (uint)uVar15;
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar1,uVar5);
        uVar18 = game_83c68dc0(uVar1,uVar5,DAT_83c78240,DAT_83c78244);
        uVar18 = game_83c68ce0(DAT_83c78238,DAT_83c7823c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78230,DAT_83c78234,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78228,DAT_83c7822c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78220,DAT_83c78224,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78218,DAT_83c7821c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar5 = DAT_83c782d4;
        uVar1 = DAT_83c782d0;
        uVar15 = CONCAT44(DAT_83c782d4,DAT_83c782d0);
        uVar17 = game_83c68d48(DAT_83c782d0,DAT_83c782d4,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        uVar3 = game_83c695c0(uVar1,uVar5,0,0);
        if ((int)uVar3 < 0) {
          uVar15 = game_83c698b0(uVar1,uVar5);
        }
        uVar3 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),0,0);
        uVar19 = (*(undefined8 *)(native_locals+0));
        if ((int)uVar3 < 0) {
          uVar19 = game_83c698b0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        }
        uVar3 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20)
                            );
        (*(uint *)(native_locals+40)) = (uint)uVar17;
        (*(uint *)(native_locals+44)) = (uint)(uVar17 >> 0x20);
        if ((int)uVar3 < 1) {
          uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
          uVar15 = CONCAT44(uVar5,uVar1);
        }
        else {
          uVar15 = game_83c68d48(uVar1,uVar5,(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
          uVar17 = (*(undefined8 *)(native_locals+0));
        }
        uVar15 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c782d8,DAT_83c782dc,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        uVar18 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar4 = DAT_83c7834c;
        uVar3 = DAT_83c78348;
        uVar11 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68d48((uint)uVar18,uVar11,DAT_83c78348,DAT_83c7834c);
        uVar15 = game_83c68ce0((*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)),(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,uVar11,uVar3,uVar4);
        uVar18 = game_83c68ce0((*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)),(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar3 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20)
                            );
        if (uVar3 == 0) goto LAB_83c54824;
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
        uVar3 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar15,uVar3);
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
        uVar11 = (uint)(uVar15 >> 0x20);
        uVar4 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar11);
        game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar11);
        (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68dc0(uVar4,uVar11,uVar4,uVar11);
        uVar18 = game_83c68dc0(uVar4,uVar11,uVar3,(*(uint *)(native_locals+52)));
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68ce0((uint)uVar18,uVar4,(uint)uVar18,uVar4);
        uVar11 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar11);
        uVar6 = (uint)(uVar15 >> 0x20);
        uVar4 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar6);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,uVar11);
        uVar18 = game_83c68dc0(uVar3,(*(uint *)(native_locals+52)),uVar3,(*(uint *)(native_locals+52)));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68ce0((uint)uVar18,uVar3,(uint)uVar18,uVar3);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar3 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68ce0(uVar4,uVar6,(uint)uVar15,uVar3);
        uVar7 = (uint)(uVar18 >> 0x20);
        uVar11 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar4,uVar6,uVar11,uVar7);
        uVar17 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
        uVar15 = game_83c68dc0(uVar11,uVar7,DAT_83c782a8,DAT_83c782ac);
        uVar15 = game_83c68ce0(DAT_83c782a0,DAT_83c782a4,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78298,DAT_83c7829c,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78290,DAT_83c78294,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78288,DAT_83c7828c,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar4 = DAT_83c7827c;
        uVar3 = DAT_83c78278;
        uVar8 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar18 = CONCAT44(DAT_83c7827c,DAT_83c78278);
        uVar19 = game_83c68ce0(DAT_83c78278,DAT_83c7827c,uVar6,uVar8);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar8,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar8);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar8,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78280,DAT_83c78284);
          uVar3 = DAT_83c782b0;
          uVar4 = DAT_83c782b4;
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar8);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c782b0,DAT_83c782b4);
          uVar3 = DAT_83c78280;
          uVar4 = DAT_83c78284;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar19 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar19 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar19 >> 0x20);
        uVar20 = game_83c68d48(uVar3,uVar2,(uint)uVar19,uVar6);
        uVar19 = game_83c68ce0((uint)uVar20,(uint)(uVar20 >> 0x20),(uint)uVar19,uVar6);
        uVar9 = (uint)(uVar19 >> 0x20);
        uVar6 = (uint)uVar19;
        uVar19 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar20 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar19;
        (*(uint *)(native_locals+60)) = (uint)(uVar19 >> 0x20);
        uVar19 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar20;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar20 >> 0x20);
        uVar19 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar19 >> 0x20);
        uVar4 = (uint)uVar19;
        uVar19 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar6);
        uVar19 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar19,
                              (uint)(uVar19 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        (*(uint *)(native_locals+24)) = (uint)uVar17;
        (*(uint *)(native_locals+28)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7826c;
        uVar3 = DAT_83c78268;
        uVar18 = CONCAT44(DAT_83c7826c,DAT_83c78268);
        uVar19 = game_83c68ce0(DAT_83c78268,DAT_83c7826c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78270,DAT_83c78274);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78270;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78274;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7825c;
        uVar3 = DAT_83c78258;
        uVar18 = CONCAT44(DAT_83c7825c,DAT_83c78258);
        uVar19 = game_83c68ce0(DAT_83c78258,DAT_83c7825c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78260,DAT_83c78264);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78260;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78264;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7824c;
        uVar3 = DAT_83c78248;
        uVar18 = CONCAT44(DAT_83c7824c,DAT_83c78248);
        uVar19 = game_83c68ce0(DAT_83c78248,DAT_83c7824c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78250,DAT_83c78254);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78250;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78254;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar11 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68ce0(uVar4,uVar8,(uint)uVar15,uVar11);
        uVar6 = (uint)(uVar18 >> 0x20);
        uVar3 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar4,uVar8,uVar3,uVar6);
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
        uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar2 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar2);
        uVar17 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
        uVar11 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar6,(uint)uVar17,uVar11);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar11);
        uVar7 = (uint)(uVar17 >> 0x20);
        uVar11 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar6,uVar11,uVar7);
        uVar19 = game_83c68dc0(uVar4,uVar2,uVar11,uVar7);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar11,uVar7);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar11 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar11);
        uVar2 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar2);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),uVar3,uVar6);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar11 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar2,(uint)uVar18,uVar11);
        uVar6 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar2,uVar3,uVar6);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
        uVar19 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar3,uVar6);
        uVar4 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),0,0);
        uVar18 = (*(undefined8 *)(native_locals+0));
        if ((int)uVar4 < 0) {
          uVar18 = game_83c698b0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        }
        uVar4 = game_83c695c0(uVar3,uVar6,0,0);
        if ((int)uVar4 < 0) {
          uVar15 = game_83c698b0(uVar3,uVar6);
        }
        uVar4 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar4 < 1) {
          uVar16 = game_83c68d48(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4))
          ;
          uVar15 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        }
        else {
          uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar6);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4))
          ;
          uVar17 = uVar16;
        }
        uVar16 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        (*(uint *)(native_locals+40)) = (uint)uVar16;
        (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
        uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar11 = (uint)(uVar16 >> 0x20);
        uVar3 = (uint)uVar16;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar11);
        uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar17 = game_83c68d48(uVar1,uVar5,uVar3,uVar11);
        uVar4 = game_83c695c0(uVar1,uVar5,0,0);
        uVar15 = CONCAT44(uVar5,uVar1);
        if ((int)uVar4 < 0) {
          uVar15 = game_83c698b0(uVar1,uVar5);
        }
        uVar4 = game_83c695c0(uVar3,uVar11,0,0);
        if ((int)uVar4 < 0) {
          uVar16 = game_83c698b0(uVar3,uVar11);
        }
        uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
        if ((int)uVar4 < 1) {
          uVar16 = game_83c68ce0(uVar3,uVar11,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68d48(uVar1,uVar5,(uint)uVar16,(uint)(uVar16 >> 0x20));
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782d8,DAT_83c782dc);
          uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
        }
        else {
          uVar16 = game_83c68d48(uVar1,uVar5,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar11);
          uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782d8,DAT_83c782dc);
        }
        (*(uint *)(native_locals+40)) = (uint)uVar16;
        (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
        uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar16,(uint)(uVar16 >> 0x20));
        (*(undefined8 *)(native_locals+72)) = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar12 = DAT_83c78368;
        uVar13 = DAT_83c7836c;
LAB_83c57e9c:
        uVar18 = CONCAT44(uVar13,uVar12);
        goto LAB_83c57eac;
      }
      uVar15 = game_83c68dc0(DAT_83c783e0,DAT_83c783e4,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
      uVar5 = DAT_83c783ec;
      uVar1 = DAT_83c783e8;
      uVar15 = game_83c68ce0(DAT_83c783e8,DAT_83c783ec,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
      uVar1 = game_83c697d0((uint)uVar15,(uint)(uVar15 >> 0x20));
      iVar14 = uVar1 - 0x10;
      iVar10 = iVar14 * 0x38;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),*(uint *)(&DAT_83c6d4e0 + iVar10),
                            *(uint *)(&DAT_83c6d4e4 + iVar10));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68dc0(uVar1,uVar5,*(uint *)(&DAT_83c6d510 + iVar10),
                            *(uint *)(&DAT_83c6d514 + iVar10));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d508 + iVar10),*(uint *)(&DAT_83c6d50c + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d500 + iVar10),*(uint *)(&DAT_83c6d504 + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d4f8 + iVar10),*(uint *)(&DAT_83c6d4fc + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d4f0 + iVar10),*(uint *)(&DAT_83c6d4f4 + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar18 = game_83c68d48(DAT_83c782d8,DAT_83c782dc,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar15 = game_83c68d48(DAT_83c782d0,DAT_83c782d4,*(uint *)(&DAT_83c6d4e8 + iVar10),
                            *(uint *)(&DAT_83c6d4ec + iVar10));
      uVar1 = DAT_83c78398;
      uVar5 = DAT_83c7839c;
      if (iVar14 < 0x70) {
        uVar1 = DAT_83c78390;
        uVar5 = DAT_83c78394;
      }
      uVar17 = game_83c68d48((uint)uVar18,uVar3,uVar1,uVar5);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar17,(uint)(uVar17 >> 0x20));
      uVar18 = game_83c68ce0((uint)uVar18,uVar3,uVar1,uVar5);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar1 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
      iVar14 = iVar14 * 0x80;
      if (uVar1 == 0) goto LAB_83c54824;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),*(uint *)(&DAT_83c70998 + iVar14),
                            *(uint *)(&DAT_83c7099c + iVar14));
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar1 = (uint)uVar18;
      uVar17 = game_83c68ce0(uVar1,uVar3,(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      uVar5 = game_83c695c0(uVar1,uVar3,0,0);
      uVar15 = uVar18;
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar1,uVar3);
      }
      uVar5 = game_83c695c0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),0,0);
      uVar19 = uVar16;
      if ((int)uVar5 < 0) {
        uVar19 = game_83c698b0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20));
      (*(uint *)(native_locals+16)) = (uint)uVar17;
      (*(uint *)(native_locals+20)) = (uint)(uVar17 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar15 = game_83c68d48((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
      }
      else {
        uVar15 = game_83c68d48(uVar1,uVar3,(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
        uVar18 = uVar16;
      }
      uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),*(uint *)(&DAT_83c70a10 + iVar14),
                            *(uint *)(&DAT_83c70a14 + iVar14));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c70a08 + iVar14),*(uint *)(&DAT_83c70a0c + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c70a00 + iVar14),*(uint *)(&DAT_83c70a04 + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c709f8 + iVar14),*(uint *)(&DAT_83c709fc + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c709f0 + iVar14),*(uint *)(&DAT_83c709f4 + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar3 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar4 = (uint)*(ulonglong *)(&DAT_83c709e0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709e4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709e0 + iVar14);
      uVar17 = game_83c68ce0(uVar4,uVar11,uVar1,uVar3);
      uVar5 = game_83c695c0(uVar4,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar4,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar3,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar3);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar3,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709e0 + iVar14),
                              *(uint *)(&DAT_83c709e4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709e8 + iVar14),
                              *(uint *)(&DAT_83c709ec + iVar14));
        uVar1 = DAT_83c782b0;
        uVar5 = DAT_83c782b4;
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709e0 + iVar14),*(uint *)(&DAT_83c709e4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar3);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782b0,DAT_83c782b4);
        uVar1 = *(uint *)(&DAT_83c709e8 + iVar14);
        uVar5 = *(uint *)(&DAT_83c709ec + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar5);
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar17 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,uVar5);
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
      uVar17 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar17 >> 0x20);
      uVar19 = game_83c68d48(uVar1,uVar4,(uint)uVar17,uVar3);
      uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar3);
      uVar6 = (uint)(uVar17 >> 0x20);
      uVar3 = (uint)uVar17;
      uVar17 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar19 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar17;
      (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
      uVar17 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
      uVar11 = (uint)(uVar17 >> 0x20);
      uVar5 = (uint)uVar17;
      uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,uVar3);
      uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      (*(uint *)(native_locals+24)) = (uint)uVar18;
      (*(uint *)(native_locals+28)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar3 = (uint)*(ulonglong *)(&DAT_83c709d0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709d4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709d0 + iVar14);
      uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
      uVar5 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709d0 + iVar14),
                              *(uint *)(&DAT_83c709d4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709d8 + iVar14),
                              *(uint *)(&DAT_83c709dc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709d0 + iVar14),*(uint *)(&DAT_83c709d4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709d8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709dc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
      uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
      uVar6 = (uint)(uVar18 >> 0x20);
      uVar3 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar3 = (uint)*(ulonglong *)(&DAT_83c709c0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709c4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709c0 + iVar14);
      uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
      uVar5 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709c0 + iVar14),
                              *(uint *)(&DAT_83c709c4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709c8 + iVar14),
                              *(uint *)(&DAT_83c709cc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709c0 + iVar14),*(uint *)(&DAT_83c709c4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709c8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709cc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
      uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
      uVar6 = (uint)(uVar18 >> 0x20);
      uVar3 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar3 = (uint)*(ulonglong *)(&DAT_83c709b0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709b4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709b0 + iVar14);
      uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
      uVar5 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709b0 + iVar14),
                              *(uint *)(&DAT_83c709b4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709b8 + iVar14),
                              *(uint *)(&DAT_83c709bc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709b0 + iVar14),*(uint *)(&DAT_83c709b4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709b8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709bc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
      uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
      uVar6 = (uint)(uVar18 >> 0x20);
      uVar3 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar3 = (uint)*(ulonglong *)(&DAT_83c709a0 + iVar14);
      uVar11 = *(uint *)(&DAT_83c709a4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709a0 + iVar14);
      uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
      uVar5 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709a0 + iVar14),
                              *(uint *)(&DAT_83c709a4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709a8 + iVar14),
                              *(uint *)(&DAT_83c709ac + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709a0 + iVar14),*(uint *)(&DAT_83c709a4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709a8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709ac + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar3 = (uint)(uVar16 >> 0x20);
      uVar1 = (uint)uVar16;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar3);
      (*(undefined8 *)(native_locals+72)) = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar18 = game_83c68d48(DAT_83c782d0,DAT_83c782d4,uVar1,uVar3);
      uVar5 = game_83c695c0(DAT_83c782d0,DAT_83c782d4,0,0);
      uVar15 = CONCAT44(DAT_83c782d4,DAT_83c782d0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(DAT_83c782d0,DAT_83c782d4);
      }
      uVar5 = game_83c695c0(uVar1,uVar3,0,0);
      if ((int)uVar5 < 0) {
        uVar16 = game_83c698b0(uVar1,uVar3);
      }
      uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar18 >> 0x20);
      (*(undefined8 *)(native_locals+32)) = uVar18;
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68ce0(uVar1,uVar3,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68d48(DAT_83c782d0,DAT_83c782d4,(uint)uVar16,(uint)(uVar16 >> 0x20));
        uVar1 = DAT_83c782d8;
        uVar5 = DAT_83c782dc;
        goto LAB_83c561d8;
      }
      uVar16 = game_83c68d48(DAT_83c782d0,DAT_83c782d4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar3);
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)((*(undefined8 *)(native_locals+72)) >> 0x20);
      uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      FIELD4((*(undefined8 *)(native_locals+72)),0) = DAT_83c782d8;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = DAT_83c782dc;
    }
LAB_83c56094:
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
LAB_83c5609c:
    (*(uint *)(native_locals+40)) = (uint)uVar16;
    (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar16,(uint)(uVar16 >> 0x20));
    (*(undefined8 *)(native_locals+64)) = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar18 = CONCAT44(DAT_83c783ac,DAT_83c783a8);
LAB_83c5610c:
    uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+64)),(uint)((*(undefined8 *)(native_locals+64)) >> 0x20),(uint)uVar18,
                          (uint)(uVar18 >> 0x20));
    uVar15 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
  }
  else {
    uVar1 = game_83c695c0(uVar5,uVar3,uVar4,uVar11);
    if (-1 < (int)uVar1) {
      uVar1 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c782c8,DAT_83c782cc);
      if ((int)uVar1 < 0) {
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        uVar5 = (uint)(uVar15 >> 0x20);
        uVar1 = (uint)uVar15;
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar1,uVar5);
        uVar18 = game_83c68dc0(uVar1,uVar5,DAT_83c78240,DAT_83c78244);
        uVar18 = game_83c68ce0(DAT_83c78238,DAT_83c7823c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78230,DAT_83c78234,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78228,DAT_83c7822c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78220,DAT_83c78224,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68ce0(DAT_83c78218,DAT_83c7821c,(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar5 = DAT_83c782ec;
        uVar1 = DAT_83c782e8;
        uVar15 = CONCAT44(DAT_83c782ec,DAT_83c782e8);
        uVar17 = game_83c68d48(DAT_83c782e8,DAT_83c782ec,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        uVar3 = game_83c695c0(uVar1,uVar5,0,0);
        if ((int)uVar3 < 0) {
          uVar15 = game_83c698b0(uVar1,uVar5);
        }
        uVar3 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),0,0);
        uVar19 = (*(undefined8 *)(native_locals+0));
        if ((int)uVar3 < 0) {
          uVar19 = game_83c698b0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        }
        uVar3 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20)
                            );
        (*(uint *)(native_locals+40)) = (uint)uVar17;
        (*(uint *)(native_locals+44)) = (uint)(uVar17 >> 0x20);
        if ((int)uVar3 < 1) {
          uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
          uVar15 = CONCAT44(uVar5,uVar1);
        }
        else {
          uVar15 = game_83c68d48(uVar1,uVar5,(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
          uVar17 = (*(undefined8 *)(native_locals+0));
        }
        uVar15 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c782f0,DAT_83c782f4,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        uVar18 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar4 = DAT_83c7833c;
        uVar3 = DAT_83c78338;
        uVar11 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68d48((uint)uVar18,uVar11,DAT_83c78338,DAT_83c7833c);
        uVar15 = game_83c68ce0((*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)),(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,uVar11,uVar3,uVar4);
        uVar18 = game_83c68ce0((*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)),(uint)uVar18,(uint)(uVar18 >> 0x20));
        uVar3 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20)
                            );
        if (uVar3 == 0) goto LAB_83c54824;
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
        uVar3 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar15,uVar3);
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
        uVar11 = (uint)(uVar15 >> 0x20);
        uVar4 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar11);
        game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar11);
        (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68dc0(uVar4,uVar11,uVar4,uVar11);
        uVar18 = game_83c68dc0(uVar4,uVar11,uVar3,(*(uint *)(native_locals+52)));
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68ce0((uint)uVar18,uVar4,(uint)uVar18,uVar4);
        uVar11 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar11);
        uVar6 = (uint)(uVar15 >> 0x20);
        uVar4 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar6);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,uVar11);
        uVar18 = game_83c68dc0(uVar3,(*(uint *)(native_locals+52)),uVar3,(*(uint *)(native_locals+52)));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68ce0((uint)uVar18,uVar3,(uint)uVar18,uVar3);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar3 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68ce0(uVar4,uVar6,(uint)uVar15,uVar3);
        uVar7 = (uint)(uVar18 >> 0x20);
        uVar11 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar4,uVar6,uVar11,uVar7);
        uVar17 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
        uVar15 = game_83c68dc0(uVar11,uVar7,DAT_83c782a8,DAT_83c782ac);
        uVar15 = game_83c68ce0(DAT_83c782a0,DAT_83c782a4,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78298,DAT_83c7829c,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78290,DAT_83c78294,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68ce0(DAT_83c78288,DAT_83c7828c,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)uVar15,(uint)(uVar15 >> 0x20));
        uVar4 = DAT_83c7827c;
        uVar3 = DAT_83c78278;
        uVar8 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar18 = CONCAT44(DAT_83c7827c,DAT_83c78278);
        uVar19 = game_83c68ce0(DAT_83c78278,DAT_83c7827c,uVar6,uVar8);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar8,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar8);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar8,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78280,DAT_83c78284);
          uVar3 = DAT_83c782b0;
          uVar4 = DAT_83c782b4;
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar8);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c782b0,DAT_83c782b4);
          uVar3 = DAT_83c78280;
          uVar4 = DAT_83c78284;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar19 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar19 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar19 >> 0x20);
        uVar20 = game_83c68d48(uVar3,uVar2,(uint)uVar19,uVar6);
        uVar19 = game_83c68ce0((uint)uVar20,(uint)(uVar20 >> 0x20),(uint)uVar19,uVar6);
        uVar9 = (uint)(uVar19 >> 0x20);
        uVar6 = (uint)uVar19;
        uVar19 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar20 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar19;
        (*(uint *)(native_locals+60)) = (uint)(uVar19 >> 0x20);
        uVar19 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar20;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar20 >> 0x20);
        uVar19 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar19 >> 0x20);
        uVar4 = (uint)uVar19;
        uVar19 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar6);
        uVar19 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar19,
                              (uint)(uVar19 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        (*(uint *)(native_locals+24)) = (uint)uVar17;
        (*(uint *)(native_locals+28)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7826c;
        uVar3 = DAT_83c78268;
        uVar18 = CONCAT44(DAT_83c7826c,DAT_83c78268);
        uVar19 = game_83c68ce0(DAT_83c78268,DAT_83c7826c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78270,DAT_83c78274);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78270;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78274;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7825c;
        uVar3 = DAT_83c78258;
        uVar18 = CONCAT44(DAT_83c7825c,DAT_83c78258);
        uVar19 = game_83c68ce0(DAT_83c78258,DAT_83c7825c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78260,DAT_83c78264);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78260;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78264;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar3 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar8,(uint)uVar18,uVar3);
        uVar9 = (uint)(uVar15 >> 0x20);
        uVar6 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar8,uVar6,uVar9);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
        uVar4 = DAT_83c7824c;
        uVar3 = DAT_83c78248;
        uVar18 = CONCAT44(DAT_83c7824c,DAT_83c78248);
        uVar19 = game_83c68ce0(DAT_83c78248,DAT_83c7824c,uVar6,uVar9);
        uVar2 = game_83c695c0(uVar3,uVar4,0,0);
        if ((int)uVar2 < 0) {
          uVar18 = game_83c698b0(uVar3,uVar4);
        }
        uVar2 = game_83c695c0(uVar6,uVar9,0,0);
        if ((int)uVar2 < 0) {
          uVar15 = game_83c698b0(uVar6,uVar9);
        }
        uVar2 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar2 < 1) {
          uVar15 = game_83c68d48(uVar6,uVar9,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar4);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78250,DAT_83c78254);
        }
        else {
          uVar15 = game_83c68d48(uVar3,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar6,uVar9);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78250;
          FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78254;
        }
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        (*(uint *)(native_locals+40)) = (uint)uVar15;
        (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar2 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar18 = game_83c68dc0(uVar11,uVar7,DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48(uVar11,uVar7,(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar8 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar11,uVar7,uVar4,uVar8);
        uVar17 = game_83c68dc0(uVar3,uVar2,DAT_83c79190,DAT_83c79194);
        uVar6 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar2,(uint)uVar17,uVar6);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar6);
        uVar9 = (uint)(uVar17 >> 0x20);
        uVar6 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar2,uVar6,uVar9);
        uVar19 = game_83c68dc0(uVar4,uVar8,uVar6,uVar9);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar8,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar6,uVar9);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar6 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar6);
        uVar8 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar8);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar6);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0(uVar11,uVar7,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar11 = (uint)(uVar15 >> 0x20);
        uVar18 = game_83c68ce0(uVar4,uVar8,(uint)uVar15,uVar11);
        uVar6 = (uint)(uVar18 >> 0x20);
        uVar3 = (uint)uVar18;
        uVar18 = game_83c68d48(uVar4,uVar8,uVar3,uVar6);
        uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
        uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
        uVar4 = (uint)(uVar18 >> 0x20);
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar18,uVar4);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
        uVar2 = (uint)(uVar18 >> 0x20);
        uVar4 = (uint)uVar18;
        uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar4,uVar2);
        uVar17 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
        uVar11 = (uint)(uVar17 >> 0x20);
        uVar19 = game_83c68d48(uVar3,uVar6,(uint)uVar17,uVar11);
        uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar11);
        uVar7 = (uint)(uVar17 >> 0x20);
        uVar11 = (uint)uVar17;
        uVar17 = game_83c68d48(uVar3,uVar6,uVar11,uVar7);
        uVar19 = game_83c68dc0(uVar4,uVar2,uVar11,uVar7);
        (*(uint *)(native_locals+56)) = (uint)uVar17;
        (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
        uVar17 = game_83c68dc0(uVar4,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        (*(uint *)(native_locals+48)) = (uint)uVar18;
        (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
        uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar11,uVar7);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,
                              (uint)(uVar18 >> 0x20));
        uVar11 = (uint)(uVar18 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar11);
        uVar2 = (uint)(uVar17 >> 0x20);
        uVar4 = (uint)uVar17;
        uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar2);
        uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
        uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar15;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar15 >> 0x20);
        uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        uVar17 = game_83c68dc0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),uVar3,uVar6);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,
                              (uint)(uVar15 >> 0x20));
        uVar11 = (uint)(uVar18 >> 0x20);
        uVar15 = game_83c68ce0(uVar4,uVar2,(uint)uVar18,uVar11);
        uVar6 = (uint)(uVar15 >> 0x20);
        uVar3 = (uint)uVar15;
        uVar17 = game_83c68d48(uVar4,uVar2,uVar3,uVar6);
        uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
        uVar19 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar3,uVar6);
        uVar4 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),0,0);
        uVar18 = (*(undefined8 *)(native_locals+0));
        if ((int)uVar4 < 0) {
          uVar18 = game_83c698b0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        }
        uVar4 = game_83c695c0(uVar3,uVar6,0,0);
        if ((int)uVar4 < 0) {
          uVar15 = game_83c698b0(uVar3,uVar6);
        }
        uVar4 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar17 >> 0x20);
        if ((int)uVar4 < 1) {
          uVar16 = game_83c68d48(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4))
          ;
          uVar15 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
        }
        else {
          uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar3,uVar6);
          uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4))
          ;
          uVar17 = uVar16;
        }
        uVar16 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,
                              (uint)(uVar17 >> 0x20));
        (*(uint *)(native_locals+40)) = (uint)uVar16;
        (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
        uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar11 = (uint)(uVar16 >> 0x20);
        uVar3 = (uint)uVar16;
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar11);
        uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar17 = game_83c68d48(uVar1,uVar5,uVar3,uVar11);
        uVar4 = game_83c695c0(uVar1,uVar5,0,0);
        uVar15 = CONCAT44(uVar5,uVar1);
        if ((int)uVar4 < 0) {
          uVar15 = game_83c698b0(uVar1,uVar5);
        }
        uVar4 = game_83c695c0(uVar3,uVar11,0,0);
        if ((int)uVar4 < 0) {
          uVar16 = game_83c698b0(uVar3,uVar11);
        }
        uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20)
                            );
        FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
        FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
        FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
        if ((int)uVar4 < 1) {
          uVar16 = game_83c68ce0(uVar3,uVar11,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68d48(uVar1,uVar5,(uint)uVar16,(uint)(uVar16 >> 0x20));
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782f0,DAT_83c782f4);
          uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
        }
        else {
          uVar16 = game_83c68d48(uVar1,uVar5,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
          uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar11);
          uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4))
          ;
          uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782f0,DAT_83c782f4);
        }
        (*(uint *)(native_locals+40)) = (uint)uVar16;
        (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
        uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar16,(uint)(uVar16 >> 0x20));
        (*(undefined8 *)(native_locals+72)) = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
        uVar12 = DAT_83c78358;
        uVar13 = DAT_83c7835c;
        goto LAB_83c57e9c;
      }
      uVar15 = game_83c68dc0(DAT_83c783e0,DAT_83c783e4,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
      uVar5 = DAT_83c783ec;
      uVar1 = DAT_83c783e8;
      uVar15 = game_83c68ce0(DAT_83c783e8,DAT_83c783ec,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
      uVar1 = game_83c697d0((uint)uVar15,(uint)(uVar15 >> 0x20));
      iVar14 = uVar1 - 0x10;
      iVar10 = iVar14 * 0x38;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),*(uint *)(&DAT_83c6d4e0 + iVar10),
                            *(uint *)(&DAT_83c6d4e4 + iVar10));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68dc0(uVar1,uVar5,*(uint *)(&DAT_83c6d510 + iVar10),
                            *(uint *)(&DAT_83c6d514 + iVar10));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d508 + iVar10),*(uint *)(&DAT_83c6d50c + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d500 + iVar10),*(uint *)(&DAT_83c6d504 + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d4f8 + iVar10),*(uint *)(&DAT_83c6d4fc + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(*(uint *)(&DAT_83c6d4f0 + iVar10),*(uint *)(&DAT_83c6d4f4 + iVar10),
                            (uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar1,uVar5,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar18 = game_83c68d48(DAT_83c782f0,DAT_83c782f4,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar5 = DAT_83c782ec;
      uVar1 = DAT_83c782e8;
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar15 = game_83c68d48(DAT_83c782e8,DAT_83c782ec,*(uint *)(&DAT_83c6d4e8 + iVar10),
                            *(uint *)(&DAT_83c6d4ec + iVar10));
      uVar3 = DAT_83c78398;
      uVar4 = DAT_83c7839c;
      if (iVar14 < 0x70) {
        uVar3 = DAT_83c78390;
        uVar4 = DAT_83c78394;
      }
      uVar17 = game_83c68d48((uint)uVar18,uVar11,uVar3,uVar4);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar17,(uint)(uVar17 >> 0x20));
      uVar18 = game_83c68ce0((uint)uVar18,uVar11,uVar3,uVar4);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar3 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
      iVar14 = iVar14 * 0x80;
      if (uVar3 == 0) goto LAB_83c54824;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),*(uint *)(&DAT_83c70998 + iVar14),
                            *(uint *)(&DAT_83c7099c + iVar14));
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar3 = (uint)uVar18;
      uVar17 = game_83c68ce0(uVar3,uVar11,(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      uVar4 = game_83c695c0(uVar3,uVar11,0,0);
      uVar15 = uVar18;
      if ((int)uVar4 < 0) {
        uVar15 = game_83c698b0(uVar3,uVar11);
      }
      uVar4 = game_83c695c0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),0,0);
      uVar19 = uVar16;
      if ((int)uVar4 < 0) {
        uVar19 = game_83c698b0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      }
      uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20));
      (*(uint *)(native_locals+16)) = (uint)uVar17;
      (*(uint *)(native_locals+20)) = (uint)(uVar17 >> 0x20);
      if ((int)uVar4 < 1) {
        uVar15 = game_83c68d48((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
      }
      else {
        uVar15 = game_83c68d48(uVar3,uVar11,(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
        uVar18 = uVar16;
      }
      uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),*(uint *)(&DAT_83c70a10 + iVar14),
                            *(uint *)(&DAT_83c70a14 + iVar14));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c70a08 + iVar14),*(uint *)(&DAT_83c70a0c + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c70a00 + iVar14),*(uint *)(&DAT_83c70a04 + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c709f8 + iVar14),*(uint *)(&DAT_83c709fc + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68ce0(*(uint *)(&DAT_83c709f0 + iVar14),*(uint *)(&DAT_83c709f4 + iVar14),
                            (uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar11 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar6 = (uint)*(ulonglong *)(&DAT_83c709e0 + iVar14);
      uVar2 = *(uint *)(&DAT_83c709e4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709e0 + iVar14);
      uVar17 = game_83c68ce0(uVar6,uVar2,uVar3,uVar11);
      uVar4 = game_83c695c0(uVar6,uVar2,0,0);
      if ((int)uVar4 < 0) {
        uVar15 = game_83c698b0(uVar6,uVar2);
      }
      uVar4 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar4 < 0) {
        uVar16 = game_83c698b0(uVar3,uVar11);
      }
      uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      if ((int)uVar4 < 1) {
        uVar16 = game_83c68d48(uVar3,uVar11,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709e0 + iVar14),
                              *(uint *)(&DAT_83c709e4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709e8 + iVar14),
                              *(uint *)(&DAT_83c709ec + iVar14));
        uVar3 = DAT_83c782b0;
        uVar4 = DAT_83c782b4;
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709e0 + iVar14),*(uint *)(&DAT_83c709e4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar11);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782b0,DAT_83c782b4);
        uVar3 = *(uint *)(&DAT_83c709e8 + iVar14);
        uVar4 = *(uint *)(&DAT_83c709ec + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar4);
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar6 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar6);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar4 = (uint)(uVar15 >> 0x20);
      uVar17 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar4);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,uVar4);
      uVar2 = (uint)(uVar15 >> 0x20);
      uVar4 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar4,uVar2);
      uVar17 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
      uVar11 = (uint)(uVar17 >> 0x20);
      uVar19 = game_83c68d48(uVar3,uVar6,(uint)uVar17,uVar11);
      uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar11);
      uVar7 = (uint)(uVar17 >> 0x20);
      uVar11 = (uint)uVar17;
      uVar17 = game_83c68d48(uVar3,uVar6,uVar11,uVar7);
      uVar19 = game_83c68dc0(uVar4,uVar2,uVar11,uVar7);
      (*(uint *)(native_locals+56)) = (uint)uVar17;
      (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
      uVar17 = game_83c68dc0(uVar4,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar11,uVar7);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar11 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar11);
      uVar2 = (uint)(uVar17 >> 0x20);
      uVar4 = (uint)uVar17;
      uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar2);
      uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,uVar11);
      uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      (*(uint *)(native_locals+24)) = (uint)uVar18;
      (*(uint *)(native_locals+28)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar6);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar4,uVar2,(uint)uVar15,uVar11);
      uVar6 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar4,uVar2,uVar3,uVar6);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
      uVar11 = (uint)*(ulonglong *)(&DAT_83c709d0 + iVar14);
      uVar2 = *(uint *)(&DAT_83c709d4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709d0 + iVar14);
      uVar17 = game_83c68ce0(uVar11,uVar2,uVar3,uVar6);
      uVar4 = game_83c695c0(uVar11,uVar2,0,0);
      if ((int)uVar4 < 0) {
        uVar15 = game_83c698b0(uVar11,uVar2);
      }
      uVar4 = game_83c695c0(uVar3,uVar6,0,0);
      if ((int)uVar4 < 0) {
        uVar16 = game_83c698b0(uVar3,uVar6);
      }
      uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar4 < 1) {
        uVar16 = game_83c68d48(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709d0 + iVar14),
                              *(uint *)(&DAT_83c709d4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709d8 + iVar14),
                              *(uint *)(&DAT_83c709dc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709d0 + iVar14),*(uint *)(&DAT_83c709d4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar6);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709d8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709dc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar6 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar6);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar4 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar4);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar4);
      uVar2 = (uint)(uVar15 >> 0x20);
      uVar4 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar4,uVar2);
      uVar18 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar3,uVar6,(uint)uVar18,uVar11);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
      uVar7 = (uint)(uVar18 >> 0x20);
      uVar11 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar3,uVar6,uVar11,uVar7);
      uVar17 = game_83c68dc0(uVar4,uVar2,uVar11,uVar7);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar4,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar11,uVar7);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar11 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar11);
      uVar2 = (uint)(uVar18 >> 0x20);
      uVar4 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar2);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar6);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar4,uVar2,(uint)uVar15,uVar11);
      uVar6 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar4,uVar2,uVar3,uVar6);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
      uVar11 = (uint)*(ulonglong *)(&DAT_83c709c0 + iVar14);
      uVar2 = *(uint *)(&DAT_83c709c4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709c0 + iVar14);
      uVar17 = game_83c68ce0(uVar11,uVar2,uVar3,uVar6);
      uVar4 = game_83c695c0(uVar11,uVar2,0,0);
      if ((int)uVar4 < 0) {
        uVar15 = game_83c698b0(uVar11,uVar2);
      }
      uVar4 = game_83c695c0(uVar3,uVar6,0,0);
      if ((int)uVar4 < 0) {
        uVar16 = game_83c698b0(uVar3,uVar6);
      }
      uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar4 < 1) {
        uVar16 = game_83c68d48(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709c0 + iVar14),
                              *(uint *)(&DAT_83c709c4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709c8 + iVar14),
                              *(uint *)(&DAT_83c709cc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709c0 + iVar14),*(uint *)(&DAT_83c709c4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar6);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709c8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709cc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar6 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar6);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar4 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar4);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar4);
      uVar2 = (uint)(uVar15 >> 0x20);
      uVar4 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar4,uVar2);
      uVar18 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar3,uVar6,(uint)uVar18,uVar11);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
      uVar7 = (uint)(uVar18 >> 0x20);
      uVar11 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar3,uVar6,uVar11,uVar7);
      uVar17 = game_83c68dc0(uVar4,uVar2,uVar11,uVar7);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar4,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar11,uVar7);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar11 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar11);
      uVar2 = (uint)(uVar18 >> 0x20);
      uVar4 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar2);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar6);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar4,uVar2,(uint)uVar15,uVar11);
      uVar6 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar4,uVar2,uVar3,uVar6);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
      uVar11 = (uint)*(ulonglong *)(&DAT_83c709b0 + iVar14);
      uVar2 = *(uint *)(&DAT_83c709b4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709b0 + iVar14);
      uVar17 = game_83c68ce0(uVar11,uVar2,uVar3,uVar6);
      uVar4 = game_83c695c0(uVar11,uVar2,0,0);
      if ((int)uVar4 < 0) {
        uVar15 = game_83c698b0(uVar11,uVar2);
      }
      uVar4 = game_83c695c0(uVar3,uVar6,0,0);
      if ((int)uVar4 < 0) {
        uVar16 = game_83c698b0(uVar3,uVar6);
      }
      uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar4 < 1) {
        uVar16 = game_83c68d48(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709b0 + iVar14),
                              *(uint *)(&DAT_83c709b4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709b8 + iVar14),
                              *(uint *)(&DAT_83c709bc + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709b0 + iVar14),*(uint *)(&DAT_83c709b4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar6);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709b8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709bc + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar6 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar6);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
      uVar4 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar4);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar4);
      uVar2 = (uint)(uVar15 >> 0x20);
      uVar4 = (uint)uVar15;
      uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar4,uVar2);
      uVar18 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar3,uVar6,(uint)uVar18,uVar11);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar11);
      uVar7 = (uint)(uVar18 >> 0x20);
      uVar11 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar3,uVar6,uVar11,uVar7);
      uVar17 = game_83c68dc0(uVar4,uVar2,uVar11,uVar7);
      (*(uint *)(native_locals+56)) = (uint)uVar18;
      (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0(uVar4,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar15;
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar11,uVar7);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar11 = (uint)(uVar15 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar11);
      uVar2 = (uint)(uVar18 >> 0x20);
      uVar4 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar4,uVar2);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar3,uVar6);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20))
      ;
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar16 = game_83c68ce0(uVar4,uVar2,(uint)uVar15,uVar11);
      uVar6 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar18 = game_83c68d48(uVar4,uVar2,uVar3,uVar6);
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar11);
      uVar11 = (uint)*(ulonglong *)(&DAT_83c709a0 + iVar14);
      uVar2 = *(uint *)(&DAT_83c709a4 + iVar14);
      uVar15 = *(ulonglong *)(&DAT_83c709a0 + iVar14);
      uVar17 = game_83c68ce0(uVar11,uVar2,uVar3,uVar6);
      uVar4 = game_83c695c0(uVar11,uVar2,0,0);
      if ((int)uVar4 < 0) {
        uVar15 = game_83c698b0(uVar11,uVar2);
      }
      uVar4 = game_83c695c0(uVar3,uVar6,0,0);
      if ((int)uVar4 < 0) {
        uVar16 = game_83c698b0(uVar3,uVar6);
      }
      uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
      if ((int)uVar4 < 1) {
        uVar16 = game_83c68d48(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709a0 + iVar14),
                              *(uint *)(&DAT_83c709a4 + iVar14));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709a8 + iVar14),
                              *(uint *)(&DAT_83c709ac + iVar14));
      }
      else {
        uVar16 = game_83c68d48(*(uint *)(&DAT_83c709a0 + iVar14),*(uint *)(&DAT_83c709a4 + iVar14),
                              (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar6);
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709a8 + iVar14);
        FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709ac + iVar14);
      }
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar11 = (uint)(uVar16 >> 0x20);
      uVar3 = (uint)uVar16;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar3,uVar11);
      (*(undefined8 *)(native_locals+72)) = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar18 = game_83c68d48(uVar1,uVar5,uVar3,uVar11);
      uVar4 = game_83c695c0(uVar1,uVar5,0,0);
      uVar15 = CONCAT44(uVar5,uVar1);
      if ((int)uVar4 < 0) {
        uVar15 = game_83c698b0(uVar1,uVar5);
      }
      uVar4 = game_83c695c0(uVar3,uVar11,0,0);
      if ((int)uVar4 < 0) {
        uVar16 = game_83c698b0(uVar3,uVar11);
      }
      uVar4 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar18;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar18 >> 0x20);
      (*(undefined8 *)(native_locals+32)) = uVar18;
      if (0 < (int)uVar4) {
        uVar16 = game_83c68d48(uVar1,uVar5,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),uVar3,uVar11);
        FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)((*(undefined8 *)(native_locals+72)) >> 0x20);
        uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        FIELD4((*(undefined8 *)(native_locals+72)),0) = DAT_83c782f0;
        FIELD4((*(undefined8 *)(native_locals+72)),4) = DAT_83c782f4;
        goto LAB_83c56094;
      }
      uVar16 = game_83c68ce0(uVar3,uVar11,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68d48(uVar1,uVar5,(uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar1 = DAT_83c782f0;
      uVar5 = DAT_83c782f4;
LAB_83c561d8:
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar5);
      uVar16 = game_83c68d48((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      goto LAB_83c5609c;
    }
    uVar1 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c782c8,DAT_83c782cc);
    if ((int)uVar1 < 0) {
      uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
      uVar5 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar1,uVar5);
      uVar18 = game_83c68dc0(uVar1,uVar5,DAT_83c78240,DAT_83c78244);
      uVar18 = game_83c68ce0(DAT_83c78238,DAT_83c7823c,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar18 = game_83c68ce0(DAT_83c78230,DAT_83c78234,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar18 = game_83c68ce0(DAT_83c78228,DAT_83c7822c,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar18 = game_83c68ce0(DAT_83c78220,DAT_83c78224,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar18 = game_83c68dc0(uVar1,uVar5,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar18 = game_83c68ce0(DAT_83c78218,DAT_83c7821c,(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar15 = game_83c68dc0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar18 = game_83c68ce0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar1 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68dc0(DAT_83c78330,DAT_83c78334,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
      uVar5 = (uint)(uVar17 >> 0x20);
      uVar15 = game_83c68d48((uint)uVar18,uVar1,(uint)uVar17,uVar5);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar18 = game_83c68ce0((uint)uVar18,uVar1,(uint)uVar17,uVar5);
      uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar18,(uint)(uVar18 >> 0x20));
      uVar1 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
      if (uVar1 == 0) goto LAB_83c54824;
      uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
      uVar1 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar15,uVar1);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar1);
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar5,uVar3);
      game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar5,uVar3);
      (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68dc0(uVar5,uVar3,uVar5,uVar3);
      uVar18 = game_83c68dc0(uVar5,uVar3,uVar1,(*(uint *)(native_locals+52)));
      uVar5 = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68ce0((uint)uVar18,uVar5,(uint)uVar18,uVar5);
      uVar3 = (uint)(uVar18 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar3);
      uVar4 = (uint)(uVar15 >> 0x20);
      uVar5 = (uint)uVar15;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar4);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,uVar3);
      uVar18 = game_83c68dc0(uVar1,(*(uint *)(native_locals+52)),uVar1,(*(uint *)(native_locals+52)));
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      uVar1 = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68ce0((uint)uVar18,uVar1,(uint)uVar18,uVar1);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar1 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68ce0(uVar5,uVar4,(uint)uVar15,uVar1);
      uVar6 = (uint)(uVar18 >> 0x20);
      uVar3 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar5,uVar4,uVar3,uVar6);
      uVar17 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar1);
      uVar15 = game_83c68dc0(uVar3,uVar6,DAT_83c782a8,DAT_83c782ac);
      uVar15 = game_83c68ce0(DAT_83c782a0,DAT_83c782a4,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar3,uVar6,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(DAT_83c78298,DAT_83c7829c,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar3,uVar6,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(DAT_83c78290,DAT_83c78294,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar3,uVar6,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68ce0(DAT_83c78288,DAT_83c7828c,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar15 = game_83c68dc0(uVar3,uVar6,(uint)uVar15,(uint)(uVar15 >> 0x20));
      uVar5 = DAT_83c7827c;
      uVar1 = DAT_83c78278;
      uVar2 = (uint)(uVar15 >> 0x20);
      uVar4 = (uint)uVar15;
      uVar18 = CONCAT44(DAT_83c7827c,DAT_83c78278);
      uVar19 = game_83c68ce0(DAT_83c78278,DAT_83c7827c,uVar4,uVar2);
      uVar11 = game_83c695c0(uVar1,uVar5,0,0);
      if ((int)uVar11 < 0) {
        uVar18 = game_83c698b0(uVar1,uVar5);
      }
      uVar11 = game_83c695c0(uVar4,uVar2,0,0);
      if ((int)uVar11 < 0) {
        uVar15 = game_83c698b0(uVar4,uVar2);
      }
      uVar11 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      if ((int)uVar11 < 1) {
        uVar15 = game_83c68d48(uVar4,uVar2,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78280,DAT_83c78284);
        uVar1 = DAT_83c782b0;
        uVar5 = DAT_83c782b4;
      }
      else {
        uVar15 = game_83c68d48(uVar1,uVar5,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar4,uVar2);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c782b0,DAT_83c782b4);
        uVar1 = DAT_83c78280;
        uVar5 = DAT_83c78284;
      }
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
      (*(uint *)(native_locals+40)) = (uint)uVar15;
      (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar11);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar18 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar18 >> 0x20);
      uVar19 = game_83c68d48(uVar3,uVar6,(uint)uVar18,uVar5);
      uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar5);
      uVar2 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar3,uVar6,uVar5,uVar2);
      uVar19 = game_83c68dc0(uVar1,uVar11,DAT_83c79190,DAT_83c79194);
      uVar4 = (uint)(uVar19 >> 0x20);
      uVar20 = game_83c68d48(uVar1,uVar11,(uint)uVar19,uVar4);
      uVar19 = game_83c68ce0((uint)uVar20,(uint)(uVar20 >> 0x20),(uint)uVar19,uVar4);
      uVar7 = (uint)(uVar19 >> 0x20);
      uVar4 = (uint)uVar19;
      uVar19 = game_83c68d48(uVar1,uVar11,uVar4,uVar7);
      uVar20 = game_83c68dc0(uVar5,uVar2,uVar4,uVar7);
      (*(uint *)(native_locals+56)) = (uint)uVar19;
      (*(uint *)(native_locals+60)) = (uint)(uVar19 >> 0x20);
      uVar19 = game_83c68dc0(uVar5,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar18;
      (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar4,uVar7);
      uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar4 = (uint)(uVar18 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar20;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar20 >> 0x20);
      uVar19 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar4);
      uVar2 = (uint)(uVar19 >> 0x20);
      uVar5 = (uint)uVar19;
      uVar19 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar2);
      uVar18 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar18,uVar4);
      uVar19 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      (*(uint *)(native_locals+24)) = (uint)uVar17;
      (*(uint *)(native_locals+28)) = (uint)(uVar17 >> 0x20);
      uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar11);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar1 = (uint)(uVar18 >> 0x20);
      uVar15 = game_83c68ce0(uVar5,uVar2,(uint)uVar18,uVar1);
      uVar7 = (uint)(uVar15 >> 0x20);
      uVar4 = (uint)uVar15;
      uVar17 = game_83c68d48(uVar5,uVar2,uVar4,uVar7);
      uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar1);
      uVar5 = DAT_83c7826c;
      uVar1 = DAT_83c78268;
      uVar18 = CONCAT44(DAT_83c7826c,DAT_83c78268);
      uVar19 = game_83c68ce0(DAT_83c78268,DAT_83c7826c,uVar4,uVar7);
      uVar11 = game_83c695c0(uVar1,uVar5,0,0);
      if ((int)uVar11 < 0) {
        uVar18 = game_83c698b0(uVar1,uVar5);
      }
      uVar11 = game_83c695c0(uVar4,uVar7,0,0);
      if ((int)uVar11 < 0) {
        uVar15 = game_83c698b0(uVar4,uVar7);
      }
      uVar11 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
      if ((int)uVar11 < 1) {
        uVar15 = game_83c68d48(uVar4,uVar7,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78270,DAT_83c78274);
      }
      else {
        uVar15 = game_83c68d48(uVar1,uVar5,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar4,uVar7);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78270;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78274;
      }
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar15;
      (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar11);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar18 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar3,uVar6,(uint)uVar18,uVar5);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar5);
      uVar2 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar3,uVar6,uVar5,uVar2);
      uVar17 = game_83c68dc0(uVar1,uVar11,DAT_83c79190,DAT_83c79194);
      uVar4 = (uint)(uVar17 >> 0x20);
      uVar19 = game_83c68d48(uVar1,uVar11,(uint)uVar17,uVar4);
      uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar4);
      uVar7 = (uint)(uVar17 >> 0x20);
      uVar4 = (uint)uVar17;
      uVar17 = game_83c68d48(uVar1,uVar11,uVar4,uVar7);
      uVar19 = game_83c68dc0(uVar5,uVar2,uVar4,uVar7);
      (*(uint *)(native_locals+56)) = (uint)uVar17;
      (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
      uVar17 = game_83c68dc0(uVar5,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar18;
      (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar4,uVar7);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar4 = (uint)(uVar18 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar4);
      uVar2 = (uint)(uVar17 >> 0x20);
      uVar5 = (uint)uVar17;
      uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar2);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
      uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar11);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar1 = (uint)(uVar18 >> 0x20);
      uVar15 = game_83c68ce0(uVar5,uVar2,(uint)uVar18,uVar1);
      uVar7 = (uint)(uVar15 >> 0x20);
      uVar4 = (uint)uVar15;
      uVar17 = game_83c68d48(uVar5,uVar2,uVar4,uVar7);
      uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar1);
      uVar5 = DAT_83c7825c;
      uVar1 = DAT_83c78258;
      uVar18 = CONCAT44(DAT_83c7825c,DAT_83c78258);
      uVar19 = game_83c68ce0(DAT_83c78258,DAT_83c7825c,uVar4,uVar7);
      uVar11 = game_83c695c0(uVar1,uVar5,0,0);
      if ((int)uVar11 < 0) {
        uVar18 = game_83c698b0(uVar1,uVar5);
      }
      uVar11 = game_83c695c0(uVar4,uVar7,0,0);
      if ((int)uVar11 < 0) {
        uVar15 = game_83c698b0(uVar4,uVar7);
      }
      uVar11 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
      if ((int)uVar11 < 1) {
        uVar15 = game_83c68d48(uVar4,uVar7,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78260,DAT_83c78264);
      }
      else {
        uVar15 = game_83c68d48(uVar1,uVar5,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar4,uVar7);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78260;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78264;
      }
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar15;
      (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar11);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar18 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar3,uVar6,(uint)uVar18,uVar5);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar5);
      uVar2 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar3,uVar6,uVar5,uVar2);
      uVar17 = game_83c68dc0(uVar1,uVar11,DAT_83c79190,DAT_83c79194);
      uVar4 = (uint)(uVar17 >> 0x20);
      uVar19 = game_83c68d48(uVar1,uVar11,(uint)uVar17,uVar4);
      uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar4);
      uVar7 = (uint)(uVar17 >> 0x20);
      uVar4 = (uint)uVar17;
      uVar17 = game_83c68d48(uVar1,uVar11,uVar4,uVar7);
      uVar19 = game_83c68dc0(uVar5,uVar2,uVar4,uVar7);
      (*(uint *)(native_locals+56)) = (uint)uVar17;
      (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
      uVar17 = game_83c68dc0(uVar5,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar18;
      (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar4,uVar7);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar4 = (uint)(uVar18 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar4);
      uVar2 = (uint)(uVar17 >> 0x20);
      uVar5 = (uint)uVar17;
      uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar2);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
      uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar11);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar1 = (uint)(uVar18 >> 0x20);
      uVar15 = game_83c68ce0(uVar5,uVar2,(uint)uVar18,uVar1);
      uVar7 = (uint)(uVar15 >> 0x20);
      uVar4 = (uint)uVar15;
      uVar17 = game_83c68d48(uVar5,uVar2,uVar4,uVar7);
      uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar1);
      uVar5 = DAT_83c7824c;
      uVar1 = DAT_83c78248;
      uVar18 = CONCAT44(DAT_83c7824c,DAT_83c78248);
      uVar19 = game_83c68ce0(DAT_83c78248,DAT_83c7824c,uVar4,uVar7);
      uVar11 = game_83c695c0(uVar1,uVar5,0,0);
      if ((int)uVar11 < 0) {
        uVar18 = game_83c698b0(uVar1,uVar5);
      }
      uVar11 = game_83c695c0(uVar4,uVar7,0,0);
      if ((int)uVar11 < 0) {
        uVar15 = game_83c698b0(uVar4,uVar7);
      }
      uVar11 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar17 >> 0x20);
      if ((int)uVar11 < 1) {
        uVar15 = game_83c68d48(uVar4,uVar7,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),DAT_83c78250,DAT_83c78254);
      }
      else {
        uVar15 = game_83c68d48(uVar1,uVar5,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar4,uVar7);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
        FIELD4((*(undefined8 *)(native_locals+64)),0) = DAT_83c78250;
        FIELD4((*(undefined8 *)(native_locals+64)),4) = DAT_83c78254;
      }
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      (*(uint *)(native_locals+40)) = (uint)uVar15;
      (*(uint *)(native_locals+44)) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar11 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar11);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar18 = game_83c68dc0(uVar3,uVar6,DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48(uVar3,uVar6,(uint)uVar18,uVar5);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar5);
      uVar2 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar3,uVar6,uVar5,uVar2);
      uVar17 = game_83c68dc0(uVar1,uVar11,DAT_83c79190,DAT_83c79194);
      uVar4 = (uint)(uVar17 >> 0x20);
      uVar19 = game_83c68d48(uVar1,uVar11,(uint)uVar17,uVar4);
      uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar4);
      uVar7 = (uint)(uVar17 >> 0x20);
      uVar4 = (uint)uVar17;
      uVar17 = game_83c68d48(uVar1,uVar11,uVar4,uVar7);
      uVar19 = game_83c68dc0(uVar5,uVar2,uVar4,uVar7);
      (*(uint *)(native_locals+56)) = (uint)uVar17;
      (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
      uVar17 = game_83c68dc0(uVar5,uVar2,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar18;
      (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar4,uVar7);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar4 = (uint)(uVar18 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar4);
      uVar2 = (uint)(uVar17 >> 0x20);
      uVar5 = (uint)uVar17;
      uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar2);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar4);
      uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0(uVar3,uVar6,(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
      uVar17 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar11);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar15 >> 0x20);
      uVar18 = game_83c68ce0(uVar5,uVar2,(uint)uVar15,uVar3);
      uVar4 = (uint)(uVar18 >> 0x20);
      uVar1 = (uint)uVar18;
      uVar18 = game_83c68d48(uVar5,uVar2,uVar1,uVar4);
      uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
      uVar18 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),DAT_83c79190,DAT_83c79194);
      uVar5 = (uint)(uVar18 >> 0x20);
      uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar18,uVar5);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar5);
      uVar11 = (uint)(uVar18 >> 0x20);
      uVar5 = (uint)uVar18;
      uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar5,uVar11);
      uVar17 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
      uVar3 = (uint)(uVar17 >> 0x20);
      uVar19 = game_83c68d48(uVar1,uVar4,(uint)uVar17,uVar3);
      uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar3);
      uVar6 = (uint)(uVar17 >> 0x20);
      uVar3 = (uint)uVar17;
      uVar17 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
      uVar19 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
      (*(uint *)(native_locals+56)) = (uint)uVar17;
      (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
      uVar17 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      (*(uint *)(native_locals+48)) = (uint)uVar18;
      (*(uint *)(native_locals+52)) = (uint)(uVar18 >> 0x20);
      uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20))
      ;
      uVar3 = (uint)(uVar18 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar18,uVar3);
      uVar11 = (uint)(uVar17 >> 0x20);
      uVar5 = (uint)uVar17;
      uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
      uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
      uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar15;
      FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar15 >> 0x20);
      uVar15 = game_83c68dc0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      uVar17 = game_83c68dc0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),uVar1,uVar4);
      uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20))
      ;
      uVar3 = (uint)(uVar18 >> 0x20);
      uVar15 = game_83c68ce0(uVar5,uVar11,(uint)uVar18,uVar3);
      uVar4 = (uint)(uVar15 >> 0x20);
      uVar1 = (uint)uVar15;
      uVar17 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
      uVar17 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
      uVar19 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),uVar1,uVar4);
      uVar5 = game_83c695c0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),0,0);
      uVar18 = (*(undefined8 *)(native_locals+0));
      if ((int)uVar5 < 0) {
        uVar18 = game_83c698b0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
      }
      uVar5 = game_83c695c0(uVar1,uVar4,0,0);
      if ((int)uVar5 < 0) {
        uVar15 = game_83c698b0(uVar1,uVar4);
      }
      uVar5 = game_83c694a0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
      FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
      FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
      FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar17;
      FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar17 >> 0x20);
      if ((int)uVar5 < 1) {
        uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
        uVar15 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
      }
      else {
        uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar4);
        uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
        uVar17 = uVar16;
      }
      uVar16 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20))
      ;
      (*(uint *)(native_locals+40)) = (uint)uVar16;
      (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
      uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar1 = (uint)(uVar16 >> 0x20);
      uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar16,uVar1);
      (*(undefined8 *)(native_locals+64)) = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
      uVar18 = game_83c68dc0(DAT_83c78350,DAT_83c78354,(uint)uVar16,uVar1);
      goto LAB_83c5610c;
    }
    uVar15 = game_83c68dc0(DAT_83c783e0,DAT_83c783e4,(uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4));
    uVar5 = DAT_83c783ec;
    uVar1 = DAT_83c783e8;
    uVar15 = game_83c68ce0(DAT_83c783e8,DAT_83c783ec,(uint)uVar15,(uint)(uVar15 >> 0x20));
    uVar15 = game_83c68d48((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
    uVar1 = game_83c697d0((uint)uVar15,(uint)(uVar15 >> 0x20));
    iVar10 = uVar1 - 0x10;
    uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),*(uint *)(&DAT_83c6d4e0 + iVar10 * 0x38),
                          *(uint *)(&DAT_83c6d4e4 + iVar10 * 0x38));
    uVar3 = (uint)(uVar18 >> 0x20);
    uVar1 = (uint)uVar18;
    uVar17 = game_83c68ce0(uVar1,uVar3,(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
    uVar5 = game_83c695c0(uVar1,uVar3,0,0);
    uVar15 = uVar18;
    if ((int)uVar5 < 0) {
      uVar15 = game_83c698b0(uVar1,uVar3);
    }
    uVar5 = game_83c695c0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),0,0);
    uVar19 = uVar16;
    if ((int)uVar5 < 0) {
      uVar19 = game_83c698b0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
    }
    uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20));
    (*(uint *)(native_locals+16)) = (uint)uVar17;
    (*(uint *)(native_locals+20)) = (uint)(uVar17 >> 0x20);
    if ((int)uVar5 < 1) {
      uVar15 = game_83c68d48((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
    }
    else {
      uVar15 = game_83c68d48(uVar1,uVar3,(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
      uVar18 = uVar16;
    }
    iVar14 = iVar10 * 0x38;
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar1 = *(uint *)(&DAT_83c6d4f0 + iVar14);
    uVar5 = *(uint *)(&DAT_83c6d4f4 + iVar14);
    uVar18 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar1,uVar5);
    uVar15 = game_83c68dc0((uint)uVar15,(uint)(uVar15 >> 0x20),uVar1,uVar5);
    uVar17 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
    uVar19 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),*(uint *)(&DAT_83c6d510 + iVar14),
                          *(uint *)(&DAT_83c6d514 + iVar14));
    uVar19 = game_83c68ce0(*(uint *)(&DAT_83c6d508 + iVar14),*(uint *)(&DAT_83c6d50c + iVar14),
                          (uint)uVar19,(uint)(uVar19 >> 0x20));
    uVar19 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar19,(uint)(uVar19 >> 0x20));
    uVar19 = game_83c68ce0(*(uint *)(&DAT_83c6d500 + iVar14),*(uint *)(&DAT_83c6d504 + iVar14),
                          (uint)uVar19,(uint)(uVar19 >> 0x20));
    uVar19 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar19,(uint)(uVar19 >> 0x20));
    uVar19 = game_83c68ce0(*(uint *)(&DAT_83c6d4f8 + iVar14),*(uint *)(&DAT_83c6d4fc + iVar14),
                          (uint)uVar19,(uint)(uVar19 >> 0x20));
    uVar17 = game_83c68dc0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20));
    uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
    uVar1 = (uint)(uVar18 >> 0x20);
    uVar5 = *(uint *)(&DAT_83c6d4e8 + iVar14);
    uVar3 = *(uint *)(&DAT_83c6d4ec + iVar14);
    if (iVar10 < 0x70) {
      uVar4 = DAT_83c78378;
      uVar11 = DAT_83c7837c;
      if (iVar10 < 0x30) {
        uVar4 = DAT_83c78370;
        uVar11 = DAT_83c78374;
      }
    }
    else {
      uVar4 = DAT_83c78388;
      uVar11 = DAT_83c7838c;
      if (iVar10 < 0xb0) {
        uVar4 = DAT_83c78380;
        uVar11 = DAT_83c78384;
      }
    }
    uVar17 = game_83c68dc0(uVar4,uVar11,uVar5,uVar3);
    uVar4 = (uint)(uVar17 >> 0x20);
    uVar15 = game_83c68d48((uint)uVar18,uVar1,(uint)uVar17,uVar4);
    uVar15 = game_83c68ce0(uVar5,uVar3,(uint)uVar15,(uint)(uVar15 >> 0x20));
    uVar18 = game_83c68ce0((uint)uVar18,uVar1,(uint)uVar17,uVar4);
    uVar18 = game_83c68ce0(uVar5,uVar3,(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar1 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    iVar10 = iVar10 * 0x80;
    if (uVar1 == 0) goto LAB_83c54824;
    uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),*(uint *)(&DAT_83c70998 + iVar10),
                          *(uint *)(&DAT_83c7099c + iVar10));
    uVar3 = (uint)(uVar18 >> 0x20);
    uVar1 = (uint)uVar18;
    uVar17 = game_83c68ce0(uVar1,uVar3,(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
    uVar5 = game_83c695c0(uVar1,uVar3,0,0);
    uVar15 = uVar18;
    if ((int)uVar5 < 0) {
      uVar15 = game_83c698b0(uVar1,uVar3);
    }
    uVar5 = game_83c695c0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),0,0);
    uVar19 = uVar16;
    if ((int)uVar5 < 0) {
      uVar19 = game_83c698b0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)));
    }
    uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar19,(uint)(uVar19 >> 0x20));
    (*(uint *)(native_locals+16)) = (uint)uVar17;
    (*(uint *)(native_locals+20)) = (uint)(uVar17 >> 0x20);
    if ((int)uVar5 < 1) {
      uVar15 = game_83c68d48((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
    }
    else {
      uVar15 = game_83c68d48(uVar1,uVar3,(*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)));
      uVar18 = uVar16;
    }
    uVar18 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),*(uint *)(&DAT_83c70a10 + iVar10),
                          *(uint *)(&DAT_83c70a14 + iVar10));
    uVar16 = game_83c68ce0(*(uint *)(&DAT_83c70a08 + iVar10),*(uint *)(&DAT_83c70a0c + iVar10),
                          (uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar16 = game_83c68ce0(*(uint *)(&DAT_83c70a00 + iVar10),*(uint *)(&DAT_83c70a04 + iVar10),
                          (uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar16 = game_83c68ce0(*(uint *)(&DAT_83c709f8 + iVar10),*(uint *)(&DAT_83c709fc + iVar10),
                          (uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar16 = game_83c68ce0(*(uint *)(&DAT_83c709f0 + iVar10),*(uint *)(&DAT_83c709f4 + iVar10),
                          (uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar3 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar4 = (uint)*(ulonglong *)(&DAT_83c709e0 + iVar10);
    uVar11 = *(uint *)(&DAT_83c709e4 + iVar10);
    uVar15 = *(ulonglong *)(&DAT_83c709e0 + iVar10);
    uVar17 = game_83c68ce0(uVar4,uVar11,uVar1,uVar3);
    uVar5 = game_83c695c0(uVar4,uVar11,0,0);
    if ((int)uVar5 < 0) {
      uVar15 = game_83c698b0(uVar4,uVar11);
    }
    uVar5 = game_83c695c0(uVar1,uVar3,0,0);
    if ((int)uVar5 < 0) {
      uVar16 = game_83c698b0(uVar1,uVar3);
    }
    uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
    if ((int)uVar5 < 1) {
      uVar16 = game_83c68d48(uVar1,uVar3,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709e0 + iVar10),
                            *(uint *)(&DAT_83c709e4 + iVar10));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709e8 + iVar10),
                            *(uint *)(&DAT_83c709ec + iVar10));
      uVar1 = DAT_83c782b0;
      uVar5 = DAT_83c782b4;
    }
    else {
      uVar16 = game_83c68d48(*(uint *)(&DAT_83c709e0 + iVar10),*(uint *)(&DAT_83c709e4 + iVar10),
                            (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar3);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c782b0,DAT_83c782b4);
      uVar1 = *(uint *)(&DAT_83c709e8 + iVar10);
      uVar5 = *(uint *)(&DAT_83c709ec + iVar10);
    }
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar5);
    (*(uint *)(native_locals+40)) = (uint)uVar16;
    (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar4 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
    uVar5 = (uint)(uVar15 >> 0x20);
    uVar17 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
    uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,uVar5);
    uVar11 = (uint)(uVar15 >> 0x20);
    uVar5 = (uint)uVar15;
    uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
    uVar17 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
    uVar3 = (uint)(uVar17 >> 0x20);
    uVar19 = game_83c68d48(uVar1,uVar4,(uint)uVar17,uVar3);
    uVar17 = game_83c68ce0((uint)uVar19,(uint)(uVar19 >> 0x20),(uint)uVar17,uVar3);
    uVar6 = (uint)(uVar17 >> 0x20);
    uVar3 = (uint)uVar17;
    uVar17 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
    uVar19 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
    (*(uint *)(native_locals+56)) = (uint)uVar17;
    (*(uint *)(native_locals+60)) = (uint)(uVar17 >> 0x20);
    uVar17 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    (*(uint *)(native_locals+48)) = (uint)uVar15;
    (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
    uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
    uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
    uVar3 = (uint)(uVar15 >> 0x20);
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar19;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar19 >> 0x20);
    uVar17 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
    uVar11 = (uint)(uVar17 >> 0x20);
    uVar5 = (uint)uVar17;
    uVar17 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
    uVar15 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar15,uVar3);
    uVar17 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar17,(uint)(uVar17 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
    FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
    (*(uint *)(native_locals+24)) = (uint)uVar18;
    (*(uint *)(native_locals+28)) = (uint)(uVar18 >> 0x20);
    uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar3 = (uint)(uVar15 >> 0x20);
    uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
    uVar4 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
    uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
    uVar3 = (uint)*(ulonglong *)(&DAT_83c709d0 + iVar10);
    uVar11 = *(uint *)(&DAT_83c709d4 + iVar10);
    uVar15 = *(ulonglong *)(&DAT_83c709d0 + iVar10);
    uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
    uVar5 = game_83c695c0(uVar3,uVar11,0,0);
    if ((int)uVar5 < 0) {
      uVar15 = game_83c698b0(uVar3,uVar11);
    }
    uVar5 = game_83c695c0(uVar1,uVar4,0,0);
    if ((int)uVar5 < 0) {
      uVar16 = game_83c698b0(uVar1,uVar4);
    }
    uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
    FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
    FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
    if ((int)uVar5 < 1) {
      uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709d0 + iVar10),
                            *(uint *)(&DAT_83c709d4 + iVar10));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709d8 + iVar10),
                            *(uint *)(&DAT_83c709dc + iVar10));
    }
    else {
      uVar16 = game_83c68d48(*(uint *)(&DAT_83c709d0 + iVar10),*(uint *)(&DAT_83c709d4 + iVar10),
                            (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709d8 + iVar10);
      FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709dc + iVar10);
    }
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
    (*(uint *)(native_locals+40)) = (uint)uVar16;
    (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar4 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
    uVar5 = (uint)(uVar15 >> 0x20);
    uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
    uVar11 = (uint)(uVar15 >> 0x20);
    uVar5 = (uint)uVar15;
    uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
    uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
    uVar3 = (uint)(uVar18 >> 0x20);
    uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
    uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
    uVar6 = (uint)(uVar18 >> 0x20);
    uVar3 = (uint)uVar18;
    uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
    uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
    (*(uint *)(native_locals+56)) = (uint)uVar18;
    (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
    uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    (*(uint *)(native_locals+48)) = (uint)uVar15;
    (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
    uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
    uVar3 = (uint)(uVar15 >> 0x20);
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
    uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
    uVar11 = (uint)(uVar18 >> 0x20);
    uVar5 = (uint)uVar18;
    uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
    uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
    FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
    uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar3 = (uint)(uVar15 >> 0x20);
    uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
    uVar4 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
    uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
    uVar3 = (uint)*(ulonglong *)(&DAT_83c709c0 + iVar10);
    uVar11 = *(uint *)(&DAT_83c709c4 + iVar10);
    uVar15 = *(ulonglong *)(&DAT_83c709c0 + iVar10);
    uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
    uVar5 = game_83c695c0(uVar3,uVar11,0,0);
    if ((int)uVar5 < 0) {
      uVar15 = game_83c698b0(uVar3,uVar11);
    }
    uVar5 = game_83c695c0(uVar1,uVar4,0,0);
    if ((int)uVar5 < 0) {
      uVar16 = game_83c698b0(uVar1,uVar4);
    }
    uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
    FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
    FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
    if ((int)uVar5 < 1) {
      uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709c0 + iVar10),
                            *(uint *)(&DAT_83c709c4 + iVar10));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709c8 + iVar10),
                            *(uint *)(&DAT_83c709cc + iVar10));
    }
    else {
      uVar16 = game_83c68d48(*(uint *)(&DAT_83c709c0 + iVar10),*(uint *)(&DAT_83c709c4 + iVar10),
                            (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709c8 + iVar10);
      FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709cc + iVar10);
    }
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
    (*(uint *)(native_locals+40)) = (uint)uVar16;
    (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar4 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
    uVar5 = (uint)(uVar15 >> 0x20);
    uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
    uVar11 = (uint)(uVar15 >> 0x20);
    uVar5 = (uint)uVar15;
    uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
    uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
    uVar3 = (uint)(uVar18 >> 0x20);
    uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
    uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
    uVar6 = (uint)(uVar18 >> 0x20);
    uVar3 = (uint)uVar18;
    uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
    uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
    (*(uint *)(native_locals+56)) = (uint)uVar18;
    (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
    uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    (*(uint *)(native_locals+48)) = (uint)uVar15;
    (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
    uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
    uVar3 = (uint)(uVar15 >> 0x20);
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
    uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
    uVar11 = (uint)(uVar18 >> 0x20);
    uVar5 = (uint)uVar18;
    uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
    uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
    FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
    uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar3 = (uint)(uVar15 >> 0x20);
    uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
    uVar4 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
    uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
    uVar3 = (uint)*(ulonglong *)(&DAT_83c709b0 + iVar10);
    uVar11 = *(uint *)(&DAT_83c709b4 + iVar10);
    uVar15 = *(ulonglong *)(&DAT_83c709b0 + iVar10);
    uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
    uVar5 = game_83c695c0(uVar3,uVar11,0,0);
    if ((int)uVar5 < 0) {
      uVar15 = game_83c698b0(uVar3,uVar11);
    }
    uVar5 = game_83c695c0(uVar1,uVar4,0,0);
    if ((int)uVar5 < 0) {
      uVar16 = game_83c698b0(uVar1,uVar4);
    }
    uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
    FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
    FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
    if ((int)uVar5 < 1) {
      uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709b0 + iVar10),
                            *(uint *)(&DAT_83c709b4 + iVar10));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709b8 + iVar10),
                            *(uint *)(&DAT_83c709bc + iVar10));
    }
    else {
      uVar16 = game_83c68d48(*(uint *)(&DAT_83c709b0 + iVar10),*(uint *)(&DAT_83c709b4 + iVar10),
                            (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709b8 + iVar10);
      FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709bc + iVar10);
    }
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
    (*(uint *)(native_locals+40)) = (uint)uVar16;
    (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar4 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar16 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar1,uVar4);
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar15 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),DAT_83c79190,DAT_83c79194);
    uVar5 = (uint)(uVar15 >> 0x20);
    uVar18 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)uVar15,uVar5);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar5);
    uVar11 = (uint)(uVar15 >> 0x20);
    uVar5 = (uint)uVar15;
    uVar15 = game_83c68d48((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),uVar5,uVar11);
    uVar18 = game_83c68dc0(uVar1,uVar4,DAT_83c79190,DAT_83c79194);
    uVar3 = (uint)(uVar18 >> 0x20);
    uVar17 = game_83c68d48(uVar1,uVar4,(uint)uVar18,uVar3);
    uVar18 = game_83c68ce0((uint)uVar17,(uint)(uVar17 >> 0x20),(uint)uVar18,uVar3);
    uVar6 = (uint)(uVar18 >> 0x20);
    uVar3 = (uint)uVar18;
    uVar18 = game_83c68d48(uVar1,uVar4,uVar3,uVar6);
    uVar17 = game_83c68dc0(uVar5,uVar11,uVar3,uVar6);
    (*(uint *)(native_locals+56)) = (uint)uVar18;
    (*(uint *)(native_locals+60)) = (uint)(uVar18 >> 0x20);
    uVar18 = game_83c68dc0(uVar5,uVar11,(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    (*(uint *)(native_locals+48)) = (uint)uVar15;
    (*(uint *)(native_locals+52)) = (uint)(uVar15 >> 0x20);
    uVar15 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),uVar3,uVar6);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
    uVar3 = (uint)(uVar15 >> 0x20);
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
    uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar15,uVar3);
    uVar11 = (uint)(uVar18 >> 0x20);
    uVar5 = (uint)uVar18;
    uVar18 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),uVar5,uVar11);
    uVar15 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
    uVar18 = game_83c68dc0((*(uint *)(native_locals+48)),(*(uint *)(native_locals+52)),(*(uint *)(native_locals+56)),(*(uint *)(native_locals+60)));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+72)),0) = (uint)uVar16;
    FIELD4((*(undefined8 *)(native_locals+72)),4) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68dc0((*(uint *)(native_locals+16)),(*(uint *)(native_locals+20)),(uint)(*(undefined8 *)(native_locals+72)),FIELD4((*(undefined8 *)(native_locals+72)),4));
    uVar18 = game_83c68dc0((*(uint *)(native_locals+24)),(*(uint *)(native_locals+28)),uVar1,uVar4);
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
    uVar15 = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    uVar3 = (uint)(uVar15 >> 0x20);
    uVar16 = game_83c68ce0(uVar5,uVar11,(uint)uVar15,uVar3);
    uVar4 = (uint)(uVar16 >> 0x20);
    uVar1 = (uint)uVar16;
    uVar18 = game_83c68d48(uVar5,uVar11,uVar1,uVar4);
    uVar18 = game_83c68ce0((uint)uVar18,(uint)(uVar18 >> 0x20),(uint)uVar15,uVar3);
    uVar3 = (uint)*(ulonglong *)(&DAT_83c709a0 + iVar10);
    uVar11 = *(uint *)(&DAT_83c709a4 + iVar10);
    uVar15 = *(ulonglong *)(&DAT_83c709a0 + iVar10);
    uVar17 = game_83c68ce0(uVar3,uVar11,uVar1,uVar4);
    uVar5 = game_83c695c0(uVar3,uVar11,0,0);
    if ((int)uVar5 < 0) {
      uVar15 = game_83c698b0(uVar3,uVar11);
    }
    uVar5 = game_83c695c0(uVar1,uVar4,0,0);
    if ((int)uVar5 < 0) {
      uVar16 = game_83c698b0(uVar1,uVar4);
    }
    uVar5 = game_83c694a0((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
    FIELD4((*(undefined8 *)(native_locals+32)),0) = (uint)uVar17;
    FIELD4((*(undefined8 *)(native_locals+32)),4) = (uint)(uVar17 >> 0x20);
    FIELD4((*(undefined8 *)(native_locals+64)),0) = (uint)uVar18;
    FIELD4((*(undefined8 *)(native_locals+64)),4) = (uint)(uVar18 >> 0x20);
    if ((int)uVar5 < 1) {
      uVar16 = game_83c68d48(uVar1,uVar4,(uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709a0 + iVar10),
                            *(uint *)(&DAT_83c709a4 + iVar10));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),*(uint *)(&DAT_83c709a8 + iVar10),
                            *(uint *)(&DAT_83c709ac + iVar10));
    }
    else {
      uVar16 = game_83c68d48(*(uint *)(&DAT_83c709a0 + iVar10),*(uint *)(&DAT_83c709a4 + iVar10),
                            (uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4));
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),uVar1,uVar4);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
      FIELD4((*(undefined8 *)(native_locals+64)),0) = *(uint *)(&DAT_83c709a8 + iVar10);
      FIELD4((*(undefined8 *)(native_locals+64)),4) = *(uint *)(&DAT_83c709ac + iVar10);
    }
    uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)(*(undefined8 *)(native_locals+64)),FIELD4((*(undefined8 *)(native_locals+64)),4));
    (*(uint *)(native_locals+40)) = (uint)uVar16;
    (*(uint *)(native_locals+44)) = (uint)(uVar16 >> 0x20);
    uVar16 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar1 = (uint)(uVar16 >> 0x20);
    uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),(uint)uVar16,uVar1);
    (*(undefined8 *)(native_locals+72)) = game_83c68ce0((uint)uVar15,(uint)(uVar15 >> 0x20),(*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)));
    uVar18 = game_83c68dc0(DAT_83c783a0,DAT_83c783a4,(uint)uVar16,uVar1);
LAB_83c57eac:
    uVar15 = game_83c68d48((uint)(*(undefined8 *)(native_locals+72)),(uint)((*(undefined8 *)(native_locals+72)) >> 0x20),(uint)uVar18,
                          (uint)(uVar18 >> 0x20));
    uVar15 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar15,(uint)(uVar15 >> 0x20));
    (*(undefined8 *)(native_locals+64)) = (*(undefined8 *)(native_locals+72));
  }
  uVar18 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+64)),(uint)((*(undefined8 *)(native_locals+64)) >> 0x20),(uint)uVar18,
                        (uint)(uVar18 >> 0x20));
  uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),(uint)uVar18,(uint)(uVar18 >> 0x20));
  uVar1 = game_83c69380((uint)uVar15,(uint)(uVar15 >> 0x20),(uint)uVar16,(uint)(uVar16 >> 0x20));
  if (uVar1 != 0) {
    uVar16 = game_83c62674(param_3,param_4,param_1,param_2,(uint *)&LAB_83c78408);
    return uVar16;
  }
LAB_83c54824:
  uVar16 = game_83c62604(param_1,param_2,(uint)uVar15,(uint)(uVar15 >> 0x20));
  return uVar16;
}
