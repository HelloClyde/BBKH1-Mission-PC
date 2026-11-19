#include "recovered.h"

uint game_83c65364(int *param_1,int *param_2,int param_3)

{
  _Alignas(16) byte native_locals[1040];
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;





  puVar1 = (*(undefined4 (*)[82])(native_locals+656));
  puVar2 = &DAT_83c78988;
  do {
    puVar5 = puVar2;
    puVar3 = puVar1;
    uVar6 = puVar5[1];
    uVar7 = puVar5[2];
    uVar8 = puVar5[3];
    *puVar3 = *puVar5;
    puVar3[1] = uVar6;
    puVar3[2] = uVar7;
    puVar3[3] = uVar8;
    puVar1 = puVar3 + 4;
    puVar2 = puVar5 + 4;
  } while (puVar5 + 4 != (undefined4 *)0x83c78ac8);
  uVar6 = puVar5[5];
  puVar3[4] = uRam83c78ac8;
  puVar3[5] = uVar6;
  game_83c6343c((uint *)param_1,(*(uint (*)[82])(native_locals+0)),param_3);
  (*(uint (*)[82])(native_locals+0))[0] = 0;
  game_83c64070((int *)(*(uint (*)[82])(native_locals+0)),(uint *)&(*(undefined8 *)(native_locals+984)),param_3);
  (*(undefined8 *)(native_locals+984)) = game_83c69150(DAT_83c788a0,DAT_83c788a4,(uint)(*(undefined8 *)(native_locals+984)),FIELD4((*(undefined8 *)(native_locals+984)),4));
  game_83c6416c((uint)(*(undefined8 *)(native_locals+984)),(uint)((*(undefined8 *)(native_locals+984)) >> 0x20),(uint *)param_2,param_3);
  uVar4 = *(uint *)(&DAT_83c78900 + param_3 * 4);
  *param_2 = *param_2 - *param_1;
  if (0 < (int)uVar4) {
    uVar9 = uVar4;
    do {
      game_83c6343c((uint *)param_2,(*(uint (*)[82])(native_locals+328)),param_3);
      game_83c65048(param_1,(int *)(*(uint (*)[82])(native_locals+328)),param_2,param_3);
      game_83c64e5c((int)(*(undefined4 (*)[82])(native_locals+656)),(int)param_2,(int)(*(uint (*)[82])(native_locals+0)),param_3);
      uVar9 = uVar9 - 1;
      uVar4 = game_83c65048((int *)(*(uint (*)[82])(native_locals+328)),(int *)(*(uint (*)[82])(native_locals+0)),param_2,param_3);
    } while (uVar9 != 0);
  }
  return uVar4;
}
