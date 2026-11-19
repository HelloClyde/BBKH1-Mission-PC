#include "recovered.h"

uint game_83c13578(char *param_1,int param_2)

{
  _Alignas(16) byte native_locals[64];
  uchar uVar1;
  bool bVar2;
  int iVar3;
  uchar *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;


  uVar6 = 0;
  uVar8 = 0;
  bVar2 = false;
  uVar1 = *param_1;
  uVar5 = 0;
  puVar4 = (uchar *)param_1;
  while (uVar1 != '\0') {
    uVar1 = *puVar4;
    iVar3 = uVar8 * 4;
    if ((((uVar1 == ' ') || (uVar1 == '\t')) || (uVar1 == ',')) ||
       (uVar7 = uVar5 + 1 & 0xffff, uVar1 == ';')) {
      uVar7 = 0;
      if (bVar2) {
        uVar5 = game_83c51024((uint)(*(uchar (*)[16])(native_locals+0)));
        uVar8 = uVar8 + 1 & 0xff;
        *(uint *)(iVar3 + param_2) = uVar5;
      }
      bVar2 = false;
      game_83c510ac((*(uchar (*)[16])(native_locals+0)),'\0',10);
    }
    else {
      bVar2 = true;
      (*(uchar (*)[16])(native_locals+0))[uVar5] = uVar1;
    }
    uVar6 = uVar6 + 1 & 0xffff;
    puVar4 = (uchar *)(param_1 + uVar6);
    uVar5 = uVar7;
    uVar1 = *puVar4;
  }
  uVar6 = 1;
  if (bVar2) {
    uVar6 = game_83c51024((uint)(*(uchar (*)[16])(native_locals+0)));
    *(uint *)(uVar8 * 4 + param_2) = uVar6;
  }
  return uVar6;
}
