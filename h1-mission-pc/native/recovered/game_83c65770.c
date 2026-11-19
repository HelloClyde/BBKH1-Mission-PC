#include "recovered.h"

uint game_83c65770(int *param_1,uint param_2,int param_3)

{
  _Alignas(16) byte native_locals[3024];
  ulonglong uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;

























  game_83c510ac((uchar *)(*(undefined4 (*)[2])(native_locals+0)),'\0',0x148);
  game_83c510ac((uchar *)(*(undefined4 (*)[2])(native_locals+328)),'\0',0x148);
  game_83c510ac((uchar *)(*(int (*)[2])(native_locals+656)),'\0',0x148);
  iVar8 = 7;
  if (*param_1 < 1) {
    if (*param_1 < 0) {
      iVar8 = 0;
      (*(int *)(native_locals+2960)) = 0;
    }
    else {
      game_83c64070(param_1,(uint *)&(*(undefined8 *)(native_locals+2952)),param_3);
      uVar4 = game_83c695c0((uint)(*(undefined8 *)(native_locals+2952)),FIELD4((*(undefined8 *)(native_locals+2952)),4),0,0);
      if ((int)uVar4 < 0) {
        (*(undefined8 *)(native_locals+2952)) = game_83c698b0((uint)(*(undefined8 *)(native_locals+2952)),FIELD4((*(undefined8 *)(native_locals+2952)),4));
      }
      uVar1 = (*(undefined8 *)(native_locals+2952)) >> 0x20;
      uVar4 = (uint)(*(undefined8 *)(native_locals+2952));
      iVar8 = 6;
      puVar7 = &DAT_83c78b10;
      iVar6 = (*(int *)(native_locals+2960));
      do {
        (*(int *)(native_locals+2960)) = iVar6;
        uVar5 = game_83c694a0(uVar4,(uint)uVar1,*puVar7,puVar7[1]);
        iVar6 = iVar8 << 3;
        puVar7 = puVar7 + -2;
        (*(int *)(native_locals+2960)) = iVar6;
        if (0 < (int)uVar5) break;
        iVar8 = iVar8 + -1;
        (*(int *)(native_locals+2960)) = iVar8 * 8;
      } while (0 < iVar8);
    }
  }
  else {
    (*(int *)(native_locals+2960)) = 0x38;
  }
  (*(undefined4 (*)[2])(native_locals+0))[0] = 1;
  (*(undefined4 *)(native_locals+8)) = DAT_83c78c68;
  (*(undefined4 *)(native_locals+12)) = DAT_83c78c6c;
  (*(uint *)(native_locals+344)) = DAT_83c78c70;
  (*(uint *)(native_locals+348)) = DAT_83c78c74;
  (*(int (*)[2])(native_locals+656))[0] = 1;
  (*(undefined4 (*)[2])(native_locals+328))[0] = 1;
  (*(undefined4 *)(native_locals+664)) = DAT_83c78c68;
  (*(undefined4 *)(native_locals+668)) = DAT_83c78c6c;
  (*(undefined4 *)(native_locals+336)) = DAT_83c78c68;
  (*(undefined4 *)(native_locals+340)) = DAT_83c78c6c;
  (*(undefined4 *)(native_locals+16)) = DAT_83c78c68;
  (*(undefined4 *)(native_locals+20)) = DAT_83c78c6c;
  game_83c65048(param_1,param_1,(int *)(*(uint (*)[82])(native_locals+1312)),param_3);
  iVar6 = 0;
  if (iVar8 == 0) {
    game_83c6343c((uint *)param_1,(*(uint (*)[2])(native_locals+984)),param_3);
  }
  else {
    if (0 < iVar8) {
      do {
        game_83c64c9c((int)(*(undefined4 (*)[2])(native_locals+0)),(int)(*(uint (*)[82])(native_locals+1312)),(int)(*(uint (*)[82])(native_locals+1968)),param_3);
        game_83c65b50((int *)(*(uint (*)[82])(native_locals+1968)),(*(int (*)[82])(native_locals+2296)),param_3);
        game_83c64c9c((int)(*(int (*)[82])(native_locals+2296)),(int)(*(int (*)[82])(native_locals+2296)),(int)(*(uint (*)[82])(native_locals+1968)),param_3);
        game_83c64c9c((int)(*(undefined4 (*)[2])(native_locals+328)),(int)(*(uint (*)[82])(native_locals+1312)),(int)(*(int (*)[82])(native_locals+2296)),param_3);
        game_83c64c9c((int)(*(uint (*)[82])(native_locals+1968)),(int)(*(int (*)[82])(native_locals+2296)),(int)(*(undefined1 (*)[328])(native_locals+2624)),param_3);
        game_83c654e8((int)(*(uint (*)[82])(native_locals+1312)),(uint)(*(undefined1 (*)[328])(native_locals+2624)),(int)(*(uint (*)[82])(native_locals+1968)),param_3);
        iVar6 = iVar6 + 1;
        game_83c6343c((*(uint (*)[82])(native_locals+1968)),(*(uint (*)[82])(native_locals+1312)),param_3);
      } while (iVar6 < iVar8);
    }
    game_83c65b50((int *)(*(uint (*)[82])(native_locals+1312)),(int *)(*(uint (*)[2])(native_locals+984)),param_3);
    (*(int *)(native_locals+992)) = param_1[2];
    (*(int *)(native_locals+996)) = param_1[3];
  }
  iVar8 = *(int *)(&DAT_83c78c78 + param_3 * 4);
  (*(undefined8 *)(native_locals+672)) = *(ulonglong *)(&DAT_83c78b20 + param_3 * 8);
  game_83c654e8((int)(*(uint (*)[82])(native_locals+1312)),(uint)(*(int (*)[2])(native_locals+656)),(int)(*(int (*)[82])(native_locals+1640)),param_3);
  uVar5 = DAT_83c78c74;
  uVar4 = DAT_83c78c70;
  while (iVar8 = iVar8 + -1, 1 < iVar8) {
    FIELD4((*(undefined8 *)(native_locals+672)),4) = (uint)((*(undefined8 *)(native_locals+672)) >> 0x20);
    uVar2 = FIELD4((*(undefined8 *)(native_locals+672)),4);
    uVar3 = (uint)(*(undefined8 *)(native_locals+672));
    (*(undefined8 *)(native_locals+672)) = game_83c68d48(uVar3,uVar2,uVar4,uVar5);
    game_83c654e8((int)(*(uint (*)[82])(native_locals+1312)),(uint)(*(int (*)[2])(native_locals+656)),(int)(*(uint (*)[82])(native_locals+1968)),param_3);
    game_83c65048((int *)(*(uint (*)[82])(native_locals+1312)),(*(int (*)[82])(native_locals+1640)),(*(int (*)[82])(native_locals+2296)),param_3);
    game_83c64e5c((int)(*(uint (*)[82])(native_locals+1968)),(int)(*(int (*)[82])(native_locals+2296)),(int)(*(int (*)[82])(native_locals+1640)),param_3);
  }
  game_83c65048((int *)(*(uint (*)[2])(native_locals+984)),(*(int (*)[82])(native_locals+1640)),(int *)(*(uint (*)[82])(native_locals+1968)),param_3);
  game_83c64e5c((int)(*(uint (*)[2])(native_locals+984)),(int)(*(uint (*)[82])(native_locals+1968)),(int)(*(int (*)[82])(native_locals+1640)),param_3);
  (*(undefined8 *)(native_locals+672)) = *(undefined8 *)((*(int *)(native_locals+2960)) + -0x7c3873d8);
  uVar4 = game_83c65048((*(int (*)[2])(native_locals+656)),(*(int (*)[82])(native_locals+1640)),(int *)param_2,param_3);
  return uVar4;
}
