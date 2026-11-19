#include "recovered.h"

uint game_83c0aff8(uint param_1)

{
  _Alignas(16) byte native_locals[56];
  int iVar1;
  uint uVar2;





  uVar2 = param_1 & 0xffff;
  iVar1 = uVar2 * 0x5c;
  if (*(short *)(&DAT_83cdc936 + iVar1) != 0) {
    *(short *)(&DAT_83cdc936 + iVar1) = *(short *)(&DAT_83cdc936 + iVar1) + -1;
    return 1;
  }
  *(undefined2 *)(&DAT_83cdc936 + iVar1) = 1;
  if ((&DAT_83cdc922)[iVar1] == '\0') {
    (&DAT_83cdc924)[iVar1] = 0;
    return 1;
  }
  if (((&DAT_83cdc934)[iVar1] == '\0') && ((&DAT_83cdc935)[iVar1] == '\0')) {
LAB_83c0b1ac:
    (&DAT_83cdc922)[uVar2 * 0x5c] = (&DAT_83cdc922)[uVar2 * 0x5c] + -1;
    game_83c0b608(uVar2);
  }
  else {
    game_83c2d0a0((&DAT_83cdc920)[iVar1],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    (*(ushort *)(native_locals+6)) = (*(ushort *)(native_locals+6)) + *(short *)(&DAT_83cdc92c + iVar1);
    (*(ushort *)(native_locals+4)) = (*(ushort *)(native_locals+4)) + *(short *)(&DAT_83cdc92a + iVar1);
    game_83c2c240((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
    if (((int)((uint)*(ushort *)(&DAT_83cdc930 + iVar1) - (uint)(byte)(&DAT_83cdc934)[iVar1]) <=
         (int)(short)(*(ushort *)(native_locals+0))) &&
       ((int)(short)(*(ushort *)(native_locals+0)) <=
        (int)((uint)*(ushort *)(&DAT_83cdc930 + iVar1) + (uint)(byte)(&DAT_83cdc934)[iVar1]))) {
      if (((int)((uint)*(ushort *)(&DAT_83cdc932 + iVar1) - (uint)(byte)(&DAT_83cdc935)[iVar1]) <=
           (int)(short)(*(ushort *)(native_locals+2))) &&
         ((int)(short)(*(ushort *)(native_locals+2)) <=
          (int)((uint)*(ushort *)(&DAT_83cdc932 + iVar1) + (uint)(byte)(&DAT_83cdc935)[iVar1])))
      goto LAB_83c0b1ac;
    }
    (&DAT_83cdc924)[uVar2 * 0x5c] = 0;
    (&DAT_83cdc922)[uVar2 * 0x5c] = 0;
  }
  return 1;
}
