#include "recovered.h"

int game_83c679f8(uint *param_1,uint *param_2,int param_3)

{
  _Alignas(16) byte native_locals[56];
  int in_v1;
  uint *puVar1;
  byte *pbVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint in_t4;
  uint uVar7;
  uint in_t6;












  pbVar2 = &(*(byte *)(native_locals+0));
  if (in_v1 == 0) {
    uVar5 = *param_1;
    uVar7 = param_1[1];
    (*(uint *)(native_locals+12)) = *param_2;
    param_1 = param_1 + 1;
    goto LAB_83c67abc;
  }
  if ((in_v1 != 2) && (in_v1 == 3)) {
    uVar7 = *param_1;
    uVar6 = param_1[1];
    (*(uint *)(native_locals+20)) = *param_2;
    param_2 = param_2 + -1;
    param_3 = param_3 + 1;
    goto LAB_83c67b04;
  }
  uVar6 = *param_1;
  uVar4 = param_1[1];
  (*(uint *)(native_locals+28)) = *param_2;
  param_1 = param_1 + -1;
  param_2 = param_2 + -2;
  param_3 = param_3 + 2;
  while( true ) {
    uVar5 = param_1[3];
    (*(undefined4 *)(native_locals+24)) = uVar6 >> (in_t4 & 0x1f) | uVar4 << (in_t6 & 0x1f);
    (*(uint *)(native_locals+36)) = param_2[3];
    if ((*(undefined4 *)(native_locals+24)) != (*(uint *)(native_locals+28))) {
      pbVar2 = (byte *)&(*(undefined4 *)(native_locals+24));
      puVar1 = &(*(uint *)(native_locals+28));
      while( true ) {
        uVar5 = *puVar1;
        pbVar2 = pbVar2 + 1;
        puVar1 = (uint *)((int)puVar1 + 1);
        if ((uint)(byte)(*(undefined4 *)(native_locals+24)) != (uint)(byte)uVar5) break;
        FIELD1((*(undefined4 *)(native_locals+24)),0) = *pbVar2;
      }
      return (uint)(byte)(*(undefined4 *)(native_locals+24)) - (uint)(byte)uVar5;
    }
    param_1 = param_1 + 4;
    param_3 = param_3 + -4;
    param_2 = param_2 + 4;
    if (param_3 == 0) {
      (*(uint *)(native_locals+32)) = uVar4 >> (in_t4 & 0x1f) | uVar5 << (in_t6 & 0x1f);
      if ((*(uint *)(native_locals+32)) == (*(uint *)(native_locals+36))) {
        return 0;
      }
      puVar3 = &(*(uint *)(native_locals+32));
      puVar1 = &(*(uint *)(native_locals+36));
      do {
        uVar5 = *puVar3;
        uVar7 = *puVar1;
        puVar3 = (uint *)((int)puVar3 + 1);
        puVar1 = (uint *)((int)puVar1 + 1);
      } while ((uint)(byte)uVar5 == (uint)(byte)uVar7);
      return (uint)(byte)uVar5 - (uint)(byte)uVar7;
    }
    uVar7 = *param_1;
    uVar6 = uVar4 >> (in_t4 & 0x1f) | uVar5 << (in_t6 & 0x1f);
    (*(uint *)(native_locals+12)) = *param_2;
    if (uVar6 != (*(uint *)(native_locals+36))) {
      (*(uint *)(native_locals+4)) = (*(uint *)(native_locals+36));
      puVar1 = &(*(uint *)(native_locals+4));
      (*(byte *)(native_locals+0)) = (byte)uVar6;
      while( true ) {
        uVar5 = *puVar1;
        pbVar2 = pbVar2 + 1;
        puVar1 = (uint *)((int)puVar1 + 1);
        if ((uint)(*(byte *)(native_locals+0)) != (uint)(byte)uVar5) break;
        (*(byte *)(native_locals+0)) = *pbVar2;
      }
      return (uint)(*(byte *)(native_locals+0)) - (uint)(byte)uVar5;
    }
LAB_83c67abc:
    uVar6 = param_1[1];
    (*(undefined4 *)(native_locals+8)) = uVar5 >> (in_t4 & 0x1f) | uVar7 << (in_t6 & 0x1f);
    (*(uint *)(native_locals+20)) = param_2[1];
    if ((*(undefined4 *)(native_locals+8)) != (*(uint *)(native_locals+12))) break;
LAB_83c67b04:
    uVar4 = param_1[2];
    (*(undefined4 *)(native_locals+16)) = uVar7 >> (in_t4 & 0x1f) | uVar6 << (in_t6 & 0x1f);
    (*(uint *)(native_locals+28)) = param_2[2];
    if ((*(undefined4 *)(native_locals+16)) != (*(uint *)(native_locals+20))) {
      pbVar2 = (byte *)&(*(undefined4 *)(native_locals+16));
      puVar1 = &(*(uint *)(native_locals+20));
      while( true ) {
        uVar5 = *puVar1;
        pbVar2 = pbVar2 + 1;
        puVar1 = (uint *)((int)puVar1 + 1);
        if ((uint)(byte)(*(undefined4 *)(native_locals+16)) != (uint)(byte)uVar5) break;
        FIELD1((*(undefined4 *)(native_locals+16)),0) = *pbVar2;
      }
      return (uint)(byte)(*(undefined4 *)(native_locals+16)) - (uint)(byte)uVar5;
    }
  }
  pbVar2 = (byte *)&(*(undefined4 *)(native_locals+8));
  puVar1 = &(*(uint *)(native_locals+12));
  while( true ) {
    uVar5 = *puVar1;
    pbVar2 = pbVar2 + 1;
    puVar1 = (uint *)((int)puVar1 + 1);
    if ((uint)(byte)(*(undefined4 *)(native_locals+8)) != (uint)(byte)uVar5) break;
    FIELD1((*(undefined4 *)(native_locals+8)),0) = *pbVar2;
  }
  return (uint)(byte)(*(undefined4 *)(native_locals+8)) - (uint)(byte)uVar5;
}
