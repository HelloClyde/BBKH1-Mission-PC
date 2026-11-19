#include "recovered.h"

int game_83c679d4(uint param_1,uint *param_2,uint param_3)

{
  _Alignas(16) byte native_locals[56];
  uint uVar1;
  uint *puVar2;
  byte *pbVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;












  iVar7 = (param_1 & 3) * 8;
  uVar9 = (param_1 & 3) * -8 + 0x20;
  puVar2 = (uint *)(param_1 & 0xfffffffc);
  uVar1 = param_3 & 3;
  pbVar3 = &(*(byte *)(native_locals+0));
  if (uVar1 == 1) {
    uVar1 = *puVar2;
    uVar5 = puVar2[1];
    (*(uint *)(native_locals+36)) = *param_2;
    puVar2 = puVar2 + 2;
    param_2 = param_2 + 1;
    param_3 = param_3 - 1;
    goto LAB_83c67a74;
  }
  if (uVar1 == 0) {
    uVar5 = *puVar2;
    uVar8 = puVar2[1];
    (*(uint *)(native_locals+12)) = *param_2;
    puVar2 = puVar2 + 1;
    goto LAB_83c67abc;
  }
  if ((uVar1 != 2) && (uVar1 == 3)) {
    uVar8 = *puVar2;
    uVar6 = puVar2[1];
    (*(uint *)(native_locals+20)) = *param_2;
    param_2 = param_2 + -1;
    param_3 = param_3 + 1;
    goto LAB_83c67b04;
  }
  uVar6 = *puVar2;
  uVar1 = puVar2[1];
  (*(uint *)(native_locals+28)) = *param_2;
  puVar2 = puVar2 + -1;
  param_2 = param_2 + -2;
  param_3 = param_3 + 2;
  while( true ) {
    uVar5 = puVar2[3];
    (*(undefined4 *)(native_locals+24)) = uVar6 >> iVar7 | uVar1 << (uVar9 & 0x1f);
    (*(uint *)(native_locals+36)) = param_2[3];
    if ((*(undefined4 *)(native_locals+24)) != (*(uint *)(native_locals+28))) {
      pbVar3 = (byte *)&(*(undefined4 *)(native_locals+24));
      puVar2 = &(*(uint *)(native_locals+28));
      while( true ) {
        uVar1 = *puVar2;
        pbVar3 = pbVar3 + 1;
        puVar2 = (uint *)((int)puVar2 + 1);
        if ((uint)(byte)(*(undefined4 *)(native_locals+24)) != (uint)(byte)uVar1) break;
        FIELD1((*(undefined4 *)(native_locals+24)),0) = *pbVar3;
      }
      return (uint)(byte)(*(undefined4 *)(native_locals+24)) - (uint)(byte)uVar1;
    }
    puVar2 = puVar2 + 4;
    param_3 = param_3 - 4;
    param_2 = param_2 + 4;
    if (param_3 == 0) {
      (*(uint *)(native_locals+32)) = uVar1 >> iVar7 | uVar5 << (uVar9 & 0x1f);
      if ((*(uint *)(native_locals+32)) == (*(uint *)(native_locals+36))) {
        return 0;
      }
      puVar4 = &(*(uint *)(native_locals+32));
      puVar2 = &(*(uint *)(native_locals+36));
      do {
        uVar1 = *puVar4;
        uVar9 = *puVar2;
        puVar4 = (uint *)((int)puVar4 + 1);
        puVar2 = (uint *)((int)puVar2 + 1);
      } while ((uint)(byte)uVar1 == (uint)(byte)uVar9);
      return (uint)(byte)uVar1 - (uint)(byte)uVar9;
    }
LAB_83c67a74:
    uVar8 = *puVar2;
    uVar1 = uVar1 >> iVar7 | uVar5 << (uVar9 & 0x1f);
    (*(uint *)(native_locals+12)) = *param_2;
    if (uVar1 != (*(uint *)(native_locals+36))) {
      (*(uint *)(native_locals+4)) = (*(uint *)(native_locals+36));
      puVar2 = &(*(uint *)(native_locals+4));
      (*(byte *)(native_locals+0)) = (byte)uVar1;
      while( true ) {
        uVar1 = *puVar2;
        pbVar3 = pbVar3 + 1;
        puVar2 = (uint *)((int)puVar2 + 1);
        if ((uint)(*(byte *)(native_locals+0)) != (uint)(byte)uVar1) break;
        (*(byte *)(native_locals+0)) = *pbVar3;
      }
      return (uint)(*(byte *)(native_locals+0)) - (uint)(byte)uVar1;
    }
LAB_83c67abc:
    uVar6 = puVar2[1];
    (*(undefined4 *)(native_locals+8)) = uVar5 >> iVar7 | uVar8 << (uVar9 & 0x1f);
    (*(uint *)(native_locals+20)) = param_2[1];
    if ((*(undefined4 *)(native_locals+8)) != (*(uint *)(native_locals+12))) break;
LAB_83c67b04:
    uVar1 = puVar2[2];
    (*(undefined4 *)(native_locals+16)) = uVar8 >> iVar7 | uVar6 << (uVar9 & 0x1f);
    (*(uint *)(native_locals+28)) = param_2[2];
    if ((*(undefined4 *)(native_locals+16)) != (*(uint *)(native_locals+20))) {
      pbVar3 = (byte *)&(*(undefined4 *)(native_locals+16));
      puVar2 = &(*(uint *)(native_locals+20));
      while( true ) {
        uVar1 = *puVar2;
        pbVar3 = pbVar3 + 1;
        puVar2 = (uint *)((int)puVar2 + 1);
        if ((uint)(byte)(*(undefined4 *)(native_locals+16)) != (uint)(byte)uVar1) break;
        FIELD1((*(undefined4 *)(native_locals+16)),0) = *pbVar3;
      }
      return (uint)(byte)(*(undefined4 *)(native_locals+16)) - (uint)(byte)uVar1;
    }
  }
  pbVar3 = (byte *)&(*(undefined4 *)(native_locals+8));
  puVar2 = &(*(uint *)(native_locals+12));
  while( true ) {
    uVar1 = *puVar2;
    pbVar3 = pbVar3 + 1;
    puVar2 = (uint *)((int)puVar2 + 1);
    if ((uint)(byte)(*(undefined4 *)(native_locals+8)) != (uint)(byte)uVar1) break;
    FIELD1((*(undefined4 *)(native_locals+8)),0) = *pbVar3;
  }
  return (uint)(byte)(*(undefined4 *)(native_locals+8)) - (uint)(byte)uVar1;
}
