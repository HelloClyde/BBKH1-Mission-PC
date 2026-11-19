#include "recovered.h"

int game_83c67818(int *param_1,int *param_2,uint param_3)

{
  _Alignas(16) byte native_locals[56];
  byte bVar1;
  byte bVar2;
  uint uVar3;
  byte *pbVar4;
  byte *pbVar5;












  uVar3 = param_3 & 3;
  pbVar4 = &(*(byte *)(native_locals+0));
  if (uVar3 == 1) {
    (*(int *)(native_locals+32)) = *param_1;
    (*(int *)(native_locals+36)) = *param_2;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 - 1;
    goto LAB_83c67898;
  }
  if (uVar3 == 0) {
    (*(undefined4 *)(native_locals+8)) = *param_1;
    (*(int *)(native_locals+12)) = *param_2;
    goto LAB_83c678d4;
  }
  if ((uVar3 != 2) && (uVar3 == 3)) {
    (*(undefined4 *)(native_locals+16)) = *param_1;
    (*(int *)(native_locals+20)) = *param_2;
    param_1 = param_1 + -1;
    param_2 = param_2 + -1;
    param_3 = param_3 + 1;
    goto LAB_83c67910;
  }
  (*(undefined4 *)(native_locals+24)) = *param_1;
  (*(int *)(native_locals+28)) = *param_2;
  param_1 = param_1 + -2;
  param_2 = param_2 + -2;
  param_3 = param_3 + 2;
  while( true ) {
    (*(int *)(native_locals+32)) = param_1[3];
    (*(int *)(native_locals+36)) = param_2[3];
    if ((*(undefined4 *)(native_locals+24)) != (*(int *)(native_locals+28))) {
      pbVar5 = (byte *)&(*(undefined4 *)(native_locals+24));
      pbVar4 = (byte *)&(*(int *)(native_locals+28));
      while( true ) {
        bVar1 = *pbVar4;
        pbVar5 = pbVar5 + 1;
        pbVar4 = pbVar4 + 1;
        if ((uint)(byte)(*(undefined4 *)(native_locals+24)) != (uint)bVar1) break;
        FIELD1((*(undefined4 *)(native_locals+24)),0) = *pbVar5;
      }
      return (uint)(byte)(*(undefined4 *)(native_locals+24)) - (uint)bVar1;
    }
    param_1 = param_1 + 4;
    param_3 = param_3 - 4;
    param_2 = param_2 + 4;
    if (param_3 == 0) {
      if ((*(int *)(native_locals+32)) == (*(int *)(native_locals+36))) {
        return 0;
      }
      pbVar5 = (byte *)&(*(int *)(native_locals+32));
      pbVar4 = (byte *)&(*(int *)(native_locals+36));
      do {
        bVar1 = *pbVar5;
        bVar2 = *pbVar4;
        pbVar5 = pbVar5 + 1;
        pbVar4 = pbVar4 + 1;
      } while ((uint)bVar1 == (uint)bVar2);
      return (uint)bVar1 - (uint)bVar2;
    }
LAB_83c67898:
    (*(undefined4 *)(native_locals+8)) = *param_1;
    (*(int *)(native_locals+12)) = *param_2;
    if ((*(int *)(native_locals+32)) != (*(int *)(native_locals+36))) {
      (*(int *)(native_locals+4)) = (*(int *)(native_locals+36));
      pbVar5 = (byte *)&(*(int *)(native_locals+4));
      (*(byte *)(native_locals+0)) = (byte)(*(int *)(native_locals+32));
      while( true ) {
        bVar1 = *pbVar5;
        pbVar4 = pbVar4 + 1;
        pbVar5 = pbVar5 + 1;
        if ((uint)(*(byte *)(native_locals+0)) != (uint)bVar1) break;
        (*(byte *)(native_locals+0)) = *pbVar4;
      }
      return (uint)(*(byte *)(native_locals+0)) - (uint)bVar1;
    }
LAB_83c678d4:
    (*(undefined4 *)(native_locals+16)) = param_1[1];
    (*(int *)(native_locals+20)) = param_2[1];
    if ((*(undefined4 *)(native_locals+8)) != (*(int *)(native_locals+12))) break;
LAB_83c67910:
    (*(undefined4 *)(native_locals+24)) = param_1[2];
    (*(int *)(native_locals+28)) = param_2[2];
    if ((*(undefined4 *)(native_locals+16)) != (*(int *)(native_locals+20))) {
      pbVar5 = (byte *)&(*(undefined4 *)(native_locals+16));
      pbVar4 = (byte *)&(*(int *)(native_locals+20));
      while( true ) {
        bVar1 = *pbVar4;
        pbVar5 = pbVar5 + 1;
        pbVar4 = pbVar4 + 1;
        if ((uint)(byte)(*(undefined4 *)(native_locals+16)) != (uint)bVar1) break;
        FIELD1((*(undefined4 *)(native_locals+16)),0) = *pbVar5;
      }
      return (uint)(byte)(*(undefined4 *)(native_locals+16)) - (uint)bVar1;
    }
  }
  pbVar5 = (byte *)&(*(undefined4 *)(native_locals+8));
  pbVar4 = (byte *)&(*(int *)(native_locals+12));
  while( true ) {
    bVar1 = *pbVar4;
    pbVar5 = pbVar5 + 1;
    pbVar4 = pbVar4 + 1;
    if ((uint)(byte)(*(undefined4 *)(native_locals+8)) != (uint)bVar1) break;
    FIELD1((*(undefined4 *)(native_locals+8)),0) = *pbVar5;
  }
  return (uint)(byte)(*(undefined4 *)(native_locals+8)) - (uint)bVar1;
}
