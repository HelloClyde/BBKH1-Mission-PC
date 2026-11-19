#include "recovered.h"

uint game_83c16450(void)

{
  _Alignas(16) byte native_locals[40];
  uint uVar1;





  uVar1 = (*h1_files->api_48)(0,(uint)(*(undefined1 (*)[4])(native_locals+0)));
  if ((uVar1 == 0xffffffff) || (uVar1 = 1, (uint)((*(int *)(native_locals+4)) * (*(int *)(native_locals+8)) * (*(int *)(native_locals+12))) < 0x80000)) {
    uVar1 = 0;
  }
  return uVar1;
}
