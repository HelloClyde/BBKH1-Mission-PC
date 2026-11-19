#include "recovered.h"

uint game_83c63b98(int *param_1,ulonglong *param_2,int param_3)

{
  _Alignas(16) byte native_locals[96];
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  ulonglong uVar6;





  iVar4 = *param_1;
  if ((iVar4 < -0x2c) ||
     ((iVar4 == -0x2c &&
      (uVar2 = game_83c695c0(param_1[4],param_1[5],DAT_83c788b8,DAT_83c788bc), (int)uVar2 < 0)))) {
    uVar6 = CONCAT44(DAT_83c7889c,DAT_83c78898);
    goto LAB_83c63e10;
  }
  if (param_3 == 1) {
    if (iVar4 == -0x2a) {
      iVar4 = 3;
      (*(undefined8 *)(native_locals+0)) = game_83c68ce0(param_1[4],param_1[5],DAT_83c788c0,DAT_83c788c4);
      (*(uint *)(native_locals+8)) = DAT_83c78898;
      (*(uint *)(native_locals+12)) = DAT_83c7889c;
      (*(undefined8 *)(native_locals+16)) = CONCAT44(DAT_83c7889c,DAT_83c78898);
    }
    else {
      if (iVar4 != -0x2b) goto LAB_83c63efc;
      (*(uint *)(native_locals+8)) = param_1[4];
      (*(uint *)(native_locals+12)) = param_1[5];
      uVar2 = DAT_83c78898;
      uVar5 = DAT_83c7889c;
LAB_83c63f54:
      iVar4 = 2;
LAB_83c63f20:
      (*(undefined8 *)(native_locals+16)) = CONCAT44(uVar5,uVar2);
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c788c4,DAT_83c788c0);
    }
  }
  else {
    if (param_3 == 2) {
      if (iVar4 != -0x2a) {
        if (iVar4 == -0x2b) {
          (*(uint *)(native_locals+8)) = param_1[4];
          (*(uint *)(native_locals+12)) = param_1[5];
          uVar2 = param_1[6];
          uVar5 = param_1[7];
          goto LAB_83c63f54;
        }
LAB_83c63efc:
        uVar2 = param_1[4];
        uVar5 = param_1[5];
        iVar4 = 1;
        (*(uint *)(native_locals+8)) = DAT_83c78898;
        (*(uint *)(native_locals+12)) = DAT_83c7889c;
        goto LAB_83c63f20;
      }
      iVar4 = 3;
      (*(undefined8 *)(native_locals+0)) = game_83c68ce0(param_1[4],param_1[5],DAT_83c788c0,DAT_83c788c4);
      (*(uint *)(native_locals+8)) = param_1[6];
      (*(uint *)(native_locals+12)) = param_1[7];
      uVar2 = DAT_83c78898;
      uVar5 = DAT_83c7889c;
    }
    else {
      if (iVar4 == -0x2a) {
        iVar4 = 3;
        (*(undefined8 *)(native_locals+0)) = game_83c68ce0(param_1[4],param_1[5],DAT_83c788c0,DAT_83c788c4);
        (*(uint *)(native_locals+8)) = param_1[6];
        (*(uint *)(native_locals+12)) = param_1[7];
      }
      else {
        if (iVar4 == -0x2b) {
          (*(uint *)(native_locals+8)) = param_1[4];
          (*(uint *)(native_locals+12)) = param_1[5];
          iVar4 = 2;
        }
        else {
          (*(uint *)(native_locals+8)) = DAT_83c78898;
          (*(uint *)(native_locals+12)) = DAT_83c7889c;
          iVar4 = 1;
        }
        (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c788c4,DAT_83c788c0);
      }
      uVar2 = param_1[iVar4 * 2 + 2];
      uVar5 = param_1[iVar4 * 2 + 3];
    }
    (*(undefined8 *)(native_locals+16)) = CONCAT44(uVar5,uVar2);
  }
  uVar5 = DAT_83c788ec;
  uVar2 = DAT_83c788e8;
  uVar6 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+16)),FIELD4((*(undefined8 *)(native_locals+16)),4),DAT_83c788e8,DAT_83c788ec);
  uVar6 = game_83c68d48((uint)uVar6,(uint)(uVar6 >> 0x20),uVar2,uVar5);
  uVar5 = (uint)(uVar6 >> 0x20);
  uVar2 = game_83c694a0((uint)uVar6,uVar5,(uint)(*(undefined8 *)(native_locals+16)),FIELD4((*(undefined8 *)(native_locals+16)),4));
  if (0 < (int)uVar2) {
    uVar6 = game_83c68d48((uint)uVar6,uVar5,DAT_83c788b8,DAT_83c788bc);
  }
  uVar3 = game_83c69380((uint)uVar6,(uint)(uVar6 >> 0x20),(uint)(*(undefined8 *)(native_locals+16)),FIELD4((*(undefined8 *)(native_locals+16)),4));
  uVar5 = DAT_83c7889c;
  uVar2 = DAT_83c78898;
  iVar4 = iVar4 + 1;
  if ((uVar3 == 0) && (iVar4 <= param_3)) {
    puVar1 = (uint *)(param_1 + iVar4 * 2);
    do {
      iVar4 = iVar4 + 1;
      uVar3 = game_83c69380(puVar1[2],puVar1[3],uVar2,uVar5);
      if (uVar3 != 0) {
        (*(undefined8 *)(native_locals+16)) = game_83c68ce0((uint)(*(undefined8 *)(native_locals+16)),FIELD4((*(undefined8 *)(native_locals+16)),4),DAT_83c788a0,DAT_83c788a4);
        break;
      }
      puVar1 = puVar1 + 2;
    } while (iVar4 <= param_3);
  }
  uVar5 = DAT_83c7888c;
  uVar2 = DAT_83c78888;
  uVar6 = game_83c68dc0(DAT_83c78888,DAT_83c7888c,(uint)(*(undefined8 *)(native_locals+16)),(uint)((*(undefined8 *)(native_locals+16)) >> 0x20));
  uVar6 = game_83c68ce0((*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)),(uint)uVar6,(uint)(uVar6 >> 0x20));
  uVar6 = game_83c68dc0(uVar2,uVar5,(uint)uVar6,(uint)(uVar6 >> 0x20));
  uVar6 = game_83c68ce0((uint)(*(undefined8 *)(native_locals+0)),FIELD4((*(undefined8 *)(native_locals+0)),4),(uint)uVar6,(uint)(uVar6 >> 0x20));
  uVar6 = game_83c68d48((uint)uVar6,(uint)(uVar6 >> 0x20),DAT_83c788c0,DAT_83c788c4);
  uVar6 = game_83c68dc0(param_1[2],param_1[3],(uint)uVar6,(uint)(uVar6 >> 0x20));
  uVar6 = game_83c68dc0((uint)uVar6,(uint)(uVar6 >> 0x20),DAT_83c788f8,DAT_83c788fc);
LAB_83c63e10:
  *param_2 = uVar6;
  return (uint)uVar6;
}
