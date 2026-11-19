#include "recovered.h"

uint game_83c65b50(int *param_1,int *param_2,int param_3)

{
  _Alignas(16) byte native_locals[2360];
  uint uVar1;
  int iVar2;
  int iVar3;
  uint extraout_v1;




















  game_83c510ac((uchar *)(*(int (*)[2])(native_locals+0)),'\0',0x148);
  game_83c510ac((*(uchar (*)[8])(native_locals+328)),'\0',0x148);
  iVar3 = *param_1;
  (*(undefined4 *)(native_locals+344)) = DAT_83c78d00;
  (*(undefined4 *)(native_locals+348)) = DAT_83c78d04;
  (*(undefined4 *)(native_locals+352)) = DAT_83c78d08;
  (*(undefined4 *)(native_locals+356)) = DAT_83c78d0c;
  (*(undefined4 *)(native_locals+8)) = DAT_83c78d00;
  (*(undefined4 *)(native_locals+12)) = DAT_83c78d04;
  (*(undefined4 *)(native_locals+16)) = DAT_83c78d08;
  (*(undefined4 *)(native_locals+20)) = DAT_83c78d0c;
  (*(undefined4 *)(native_locals+336)) = DAT_83c78d00;
  (*(undefined4 *)(native_locals+340)) = DAT_83c78d04;
  (*(uchar (*)[8])(native_locals+328))[0] = '\x01';
  (*(uchar (*)[8])(native_locals+328))[1] = '\0';
  (*(uchar (*)[8])(native_locals+328))[2] = '\0';
  (*(uchar (*)[8])(native_locals+328))[3] = '\0';
  (*(int (*)[2])(native_locals+0))[0] = 0;
  game_83c6343c((uint *)param_1,(*(uint (*)[82])(native_locals+656)),param_3);
  (*(uint (*)[82])(native_locals+656))[0] = (*(uint (*)[82])(native_locals+656))[0] + (iVar3 / 2) * -2;
  game_83c64070((int *)(*(uint (*)[82])(native_locals+656)),&(*(uint *)(native_locals+2296)),param_3);
  uVar1 = game_83c65d68((*(uint *)(native_locals+2296)),(*(uint *)(native_locals+2300)));
  game_83c6416c(uVar1,extraout_v1,(*(uint (*)[82])(native_locals+1312)),param_3);
  game_83c65048((int *)(*(uint (*)[82])(native_locals+656)),(*(int (*)[2])(native_locals+0)),(*(int (*)[82])(native_locals+984)),param_3);
  iVar2 = *(int *)(&DAT_83c78d10 + param_3 * 4);
  if (0 < iVar2) {
    do {
      game_83c65048((int *)(*(uint (*)[82])(native_locals+1312)),(int *)(*(uint (*)[82])(native_locals+1312)),(*(int (*)[82])(native_locals+1640)),param_3);
      game_83c65048((*(int (*)[82])(native_locals+1640)),(*(int (*)[82])(native_locals+984)),(int *)(*(uint (*)[82])(native_locals+1968)),param_3);
      game_83c64e5c((int)(*(uchar (*)[8])(native_locals+328)),(int)(*(uint (*)[82])(native_locals+1968)),(int)(*(int (*)[82])(native_locals+1640)),param_3);
      game_83c65048((int *)(*(uint (*)[82])(native_locals+1312)),(*(int (*)[82])(native_locals+1640)),(int *)(*(uint (*)[82])(native_locals+1968)),param_3);
      iVar2 = iVar2 + -1;
      game_83c6343c((*(uint (*)[82])(native_locals+1968)),(*(uint (*)[82])(native_locals+1312)),param_3);
    } while (iVar2 != 0);
  }
  game_83c65048((int *)(*(uint (*)[82])(native_locals+656)),(int *)(*(uint (*)[82])(native_locals+1312)),param_2,param_3);
  uVar1 = *param_2 + iVar3 / 2;
  *param_2 = uVar1;
  return uVar1;
}
