#include "recovered.h"

uint game_83c11af0(void)

{
  _Alignas(16) byte native_locals[48];
  uint uVar1;
  uint uVar2;













  uVar1 = game_83c0ddc8(&(*(ushort *)(native_locals+0)),&(*(short *)(native_locals+2)),&(*(short *)(native_locals+4)),&(*(uchar *)(native_locals+6)),&(*(uchar *)(native_locals+7)),(char *)(*(uchar (*)[2])(native_locals+8)),&(*(ushort *)(native_locals+10)),
                       &(*(ushort *)(native_locals+12)),(short *)&(*(ushort *)(native_locals+14)),(short *)&(*(ushort *)(native_locals+16)),(char *)&(*(uchar *)(native_locals+18)),
                       (char *)(*(uchar (*)[5])(native_locals+19)));
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar1 = game_83c0d9d0((*(ushort *)(native_locals+0)),(*(short *)(native_locals+2)),(*(short *)(native_locals+4)),(*(uchar *)(native_locals+6)),(*(uchar *)(native_locals+7)),(*(uchar (*)[2])(native_locals+8))[0],(*(ushort *)(native_locals+10)),(*(ushort *)(native_locals+12)),
                         (*(ushort *)(native_locals+14)),(*(ushort *)(native_locals+16)),(*(uchar *)(native_locals+18)),(*(uchar (*)[5])(native_locals+19))[0]);
    uVar2 = 0;
    if (uVar1 != 0xffff) {
      game_83c0e550(uVar1);
      uVar2 = 1;
    }
  }
  return uVar2;
}
