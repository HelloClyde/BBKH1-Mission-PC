#include "recovered.h"

char game_83c178f4(void)

{
  _Alignas(16) byte native_locals[48];
  byte bVar1;
  uint uVar2;




  bVar1 = 0;
joined_r0x83c1790c:
  do {
    while( true ) {
      if (DAT_83c793ea != '\0') {
        return DAT_83c793ea;
      }
      (*h1_gui->api_854)((uint)&(*(uint *)(native_locals+0)));
      if ((*(uint *)(native_locals+0)) != 4) break;
      bVar1 = bVar1 + 1;
      if (0x18 < bVar1) {
        (*(uint *)(native_locals+0)) = 1;
        bVar1 = 0;
        (*h1_gui->api_858)(1,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
      }
    }
    if (4 < (int)(*(uint *)(native_locals+0))) {
      if ((*(uint *)(native_locals+0)) == 0x10) {
        uVar2 = game_83c17d94(&(*(uint *)(native_locals+0)));
        if (uVar2 == 0xfe) {
          return -2;
        }
      }
      else if ((*(uint *)(native_locals+0)) == 0x144) {
        DAT_83c79454 = DAT_83c79454 + 1;
        if (DAT_83c79454 == -0x15a0) {
          DAT_83c79454 = 1;
        }
        uVar2 = game_83c17aac();
        if ((uVar2 != 0) || (DAT_83c79440 != 0)) {
          game_83c2e9f0();
        }
      }
      break;
    }
    if ((*(uint *)(native_locals+0)) == 1) goto LAB_83c179b4;
    if ((*(uint *)(native_locals+0)) != 2) break;
    DAT_83c793cc = FIELD2((*(undefined4 *)(native_locals+8)),2);
    DAT_83c79414 = (undefined2)(*(undefined4 *)(native_locals+8));
    uVar2 = game_83c186dc(&(*(uint *)(native_locals+0)));
  } while (uVar2 != 0);
  goto LAB_83c17954;
LAB_83c179b4:
  DAT_83c793cc = FIELD2((*(undefined4 *)(native_locals+8)),2);
  DAT_83c79414 = (undefined2)(*(undefined4 *)(native_locals+8));
  uVar2 = game_83c18300(&(*(uint *)(native_locals+0)));
  if (uVar2 != 0) goto joined_r0x83c1790c;
  game_83c2f3d0();
LAB_83c17954:
  game_83c15d58((int *)&(*(uint *)(native_locals+0)));
  goto joined_r0x83c1790c;
}
