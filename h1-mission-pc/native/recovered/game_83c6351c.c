#include "recovered.h"

uint game_83c6351c(int *param_1,ulonglong *param_2,int param_3)

{
  _Alignas(16) byte native_locals[136];
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 in_t0;
  undefined4 in_t1;
  uint *puVar7;
  int iVar8;
  int iVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  ulonglong uVar12;













  uVar3 = DAT_83c788dc;
  uVar2 = DAT_83c788d8;
  uVar6 = DAT_83c788b4;
  uVar4 = DAT_83c788b0;
  uVar10 = CONCAT44(in_t1,in_t0);
  (*(uint *)(native_locals+56)) = (uint)(param_3 < 5);
  if ((*(uint *)(native_locals+56)) == 0) {
    (*(undefined8 *)(native_locals+16)) = *(ulonglong *)(param_1 + 4);
    uVar10 = *(ulonglong *)(param_1 + 4);
    (*(undefined8 *)(native_locals+48)) = CONCAT44(DAT_83c788a4,DAT_83c788a0);
    (*(uint *)(native_locals+72)) = DAT_83c788a0;
    (*(uint *)(native_locals+76)) = DAT_83c788a4;
    while( true ) {
      uVar5 = (uint)(uVar10 >> 0x20);
      uVar1 = game_83c695c0((uint)uVar10,uVar5,uVar2,uVar3);
      if (-1 < (int)uVar1) break;
      (*(undefined8 *)(native_locals+48)) = game_83c68dc0((uint)(*(undefined8 *)(native_locals+48)),FIELD4((*(undefined8 *)(native_locals+48)),4),uVar4,uVar6);
      uVar10 = game_83c68dc0((uint)uVar10,uVar5,uVar4,uVar6);
    }
    iVar9 = 2;
    iVar8 = 0x10;
    (*(undefined8 *)(native_locals+16)) = uVar10;
    do {
      puVar7 = (uint *)((int)(*(uint (*)[4])(native_locals+0)) + iVar8 + 8);
      uVar10 = game_83c68dc0(*(uint *)((int)param_1 + iVar8 + 8),
                            *(uint *)((int)param_1 + iVar8 + 0xc),(uint)(*(undefined8 *)(native_locals+48)),FIELD4((*(undefined8 *)(native_locals+48)),4));
      uVar1 = (uint)(uVar10 >> 0x20);
      uVar2 = (uint)uVar10;
      *puVar7 = uVar2;
      *(uint *)((int)(*(uint (*)[4])(native_locals+0)) + iVar8 + 0xc) = uVar1;
      uVar10 = game_83c68ce0(uVar2,uVar1,DAT_83c78890,DAT_83c78894);
      uVar10 = game_83c68d48((uint)uVar10,(uint)(uVar10 >> 0x20),DAT_83c78890,DAT_83c78894);
      uVar6 = DAT_83c78884;
      uVar4 = DAT_83c78880;
      uVar5 = (uint)(uVar10 >> 0x20);
      uVar3 = game_83c694a0((uint)uVar10,uVar5,uVar2,uVar1);
      iVar9 = iVar9 + 1;
      if (0 < (int)uVar3) {
        uVar10 = game_83c68d48((uint)uVar10,uVar5,uVar4,uVar6);
      }
      uVar4 = (uint)(uVar10 >> 0x20);
      uVar11 = game_83c68d48(uVar2,uVar1,(uint)uVar10,uVar4);
      *puVar7 = (uint)uVar11;
      *(int *)((int)(*(uint (*)[4])(native_locals+0)) + iVar8 + 0xc) = (int)(uVar11 >> 0x20);
      uVar10 = game_83c68dc0((uint)uVar10,uVar4,DAT_83c78888,DAT_83c7888c);
      uVar10 = game_83c68ce0(*(uint *)((int)(*(uint (*)[4])(native_locals+0)) + iVar8),
                            *(uint *)((int)(*(uint (*)[4])(native_locals+0)) + iVar8 + 4),(uint)uVar10,
                            (uint)(uVar10 >> 0x20));
      uVar6 = DAT_83c788f4;
      uVar4 = DAT_83c788f0;
      *(int *)((int)(*(uint (*)[4])(native_locals+0)) + iVar8) = (int)uVar10;
      *(int *)((int)(*(uint (*)[4])(native_locals+0)) + iVar8 + 4) = (int)(uVar10 >> 0x20);
      uVar10 = (*(undefined8 *)(native_locals+32));
      iVar8 = iVar9 * 8;
    } while (iVar9 < 5);
    uVar2 = (uint)(*(undefined8 *)(native_locals+32));
    uVar3 = FIELD4((*(undefined8 *)(native_locals+32)),4);
    uVar11 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+32)),FIELD4((*(undefined8 *)(native_locals+32)),4),DAT_83c788f0,DAT_83c788f4);
    uVar11 = game_83c68d48((uint)uVar11,(uint)(uVar11 >> 0x20),uVar4,uVar6);
    uVar6 = (uint)(uVar11 >> 0x20);
    uVar4 = game_83c694a0((uint)uVar11,uVar6,uVar2,uVar3);
    (*(uint *)(native_locals+64)) = uVar2;
    (*(uint *)(native_locals+68)) = uVar3;
    iVar8 = 5;
    if (0 < (int)uVar4) {
      uVar11 = game_83c68d48((uint)uVar11,uVar6,DAT_83c788d0,DAT_83c788d4);
    }
    uVar11 = game_83c68d48(uVar2,uVar3,(uint)uVar11,(uint)(uVar11 >> 0x20));
    uVar1 = game_83c69380((uint)uVar11,(uint)(uVar11 >> 0x20),DAT_83c788c8,DAT_83c788cc);
    uVar6 = DAT_83c7889c;
    uVar4 = DAT_83c78898;
    if (uVar1 == 0) {
      uVar1 = game_83c69380((*(uint *)(native_locals+40)),(*(uint *)(native_locals+44)),DAT_83c78898,DAT_83c7889c);
      if (uVar1 == 0) {
        if ((*(uint *)(native_locals+56)) == 0) {
          puVar7 = (uint *)(param_1 + 0xc);
          do {
            uVar1 = game_83c69380(*puVar7,puVar7[1],uVar4,uVar6);
            iVar8 = iVar8 + 1;
            puVar7 = puVar7 + 2;
            uVar2 = (*(uint *)(native_locals+64));
            uVar3 = (*(uint *)(native_locals+68));
            if (uVar1 != 0) goto LAB_83c63b6c;
          } while (iVar8 <= param_3);
        }
      }
      else {
LAB_83c63b6c:
        uVar10 = game_83c68ce0(uVar2,uVar3,(*(uint *)(native_locals+72)),(*(uint *)(native_locals+76)));
        (*(undefined8 *)(native_locals+32)) = uVar10;
      }
    }
    uVar10 = game_83c68dc0(DAT_83c78888,DAT_83c7888c,(uint)uVar10,(uint)(uVar10 >> 0x20));
    uVar10 = game_83c68ce0((*(uint (*)[2])(native_locals+24))[0],(*(uint (*)[2])(native_locals+24))[1],(uint)uVar10,(uint)(uVar10 >> 0x20));
    uVar10 = game_83c68dc0(DAT_83c78888,DAT_83c7888c,(uint)uVar10,(uint)(uVar10 >> 0x20));
    uVar10 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+16)),FIELD4((*(undefined8 *)(native_locals+16)),4),(uint)uVar10,(uint)(uVar10 >> 0x20));
    uVar10 = game_83c69150((uint)uVar10,(uint)(uVar10 >> 0x20),(uint)(*(undefined8 *)(native_locals+48)),FIELD4((*(undefined8 *)(native_locals+48)),4));
    goto LAB_83c6359c;
  }
  if (param_3 == 1) {
    uVar10 = *(ulonglong *)(param_1 + 4);
    goto LAB_83c6359c;
  }
  if (param_3 == 2) {
    uVar10 = *(ulonglong *)(param_1 + 6);
LAB_83c6378c:
    uVar11 = game_83c68dc0(DAT_83c78888,DAT_83c7888c,(uint)uVar10,(uint)(uVar10 >> 0x20));
    uVar10 = *(ulonglong *)(param_1 + 4);
  }
  else {
    if (param_3 == 3) {
      uVar10 = game_83c68dc0(DAT_83c78888,DAT_83c7888c,param_1[8],param_1[9]);
      uVar10 = game_83c68ce0(param_1[6],param_1[7],(uint)uVar10,(uint)(uVar10 >> 0x20));
      goto LAB_83c6378c;
    }
    if (param_3 != 4) goto LAB_83c6359c;
    uVar10 = game_83c68dc0(DAT_83c78888,DAT_83c7888c,param_1[6],param_1[7]);
    uVar10 = game_83c68ce0(param_1[4],param_1[5],(uint)uVar10,(uint)(uVar10 >> 0x20));
    uVar11 = game_83c68dc0(DAT_83c78888,DAT_83c7888c,DAT_83c78888,DAT_83c7888c);
    uVar12 = game_83c68dc0(DAT_83c78888,DAT_83c7888c,param_1[10],param_1[0xb]);
    uVar12 = game_83c68ce0(param_1[8],param_1[9],(uint)uVar12,(uint)(uVar12 >> 0x20));
    uVar11 = game_83c68dc0((uint)uVar11,(uint)(uVar11 >> 0x20),(uint)uVar12,(uint)(uVar12 >> 0x20));
  }
  uVar10 = game_83c68ce0((uint)uVar10,(uint)(uVar10 >> 0x20),(uint)uVar11,(uint)(uVar11 >> 0x20));
LAB_83c6359c:
  uVar10 = game_83c68dc0((uint)uVar10,(uint)(uVar10 >> 0x20),param_1[2],param_1[3]);
  uVar2 = DAT_83c78884;
  uVar6 = DAT_83c78880;
  iVar8 = *param_1;
  uVar4 = 0;
  if (1 < iVar8) {
    iVar9 = iVar8 + -1;
    do {
      uVar10 = game_83c68dc0((uint)uVar10,(uint)(uVar10 >> 0x20),uVar6,uVar2);
      uVar4 = (uint)uVar10;
      iVar9 = iVar9 + -1;
    } while (iVar9 != 0);
  }
  iVar9 = 1;
  if (iVar8 < 1) {
    do {
      uVar10 = game_83c68dc0((uint)uVar10,(uint)(uVar10 >> 0x20),DAT_83c78888,DAT_83c7888c);
      iVar9 = iVar9 + -1;
    } while (iVar8 < iVar9);
    uVar4 = 0;
  }
  *param_2 = uVar10;
  return uVar4;
}
