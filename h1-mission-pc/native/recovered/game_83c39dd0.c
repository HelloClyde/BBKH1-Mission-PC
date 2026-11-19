#include "recovered.h"

uint game_83c39dd0(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[96];
  uint *puVar1;
  bool bVar2;
  char cVar3;
  uchar *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  uint uVar9;
  char *pcVar10;
  char *pcVar11;
  uint uVar12;






  uVar9 = 0;
  do {
    puVar4 = (uchar *)(*h1_gui->api_860)(0xb);
    (*(uint (*)[4])(native_locals+8))[uVar9] = (uint)puVar4;
    game_83c510ac(puVar4,'\0',0xb);
    uVar9 = uVar9 + 1 & 0xff;
  } while (uVar9 < 4);
  iVar5 = *param_2;
  *param_2 = iVar5 + 1;
  game_83c510d4((uchar *)(*(short (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar5 + 1),2);
  iVar5 = *param_2 + 3;
  iVar7 = *param_2 + 2;
  *param_2 = iVar7;
  pcVar8 = (char *)(param_1 + iVar5);
  uVar12 = (uint)*(byte *)(param_1 + iVar7);
  *param_2 = iVar5;
  iVar5 = game_83c50d94(pcVar8);
  iVar5 = *param_2 + iVar5 + 1;
  pcVar10 = (char *)(param_1 + iVar5);
  *param_2 = iVar5;
  iVar5 = game_83c50d94(pcVar10);
  iVar5 = *param_2 + iVar5 + 1;
  pcVar11 = (char *)(param_1 + iVar5);
  *param_2 = iVar5;
  iVar5 = game_83c50d94(pcVar11);
  *param_2 = *param_2 + iVar5 + 1;
  uVar9 = game_83c35ccc((*(short (*)[4])(native_locals+0))[0],uVar12,pcVar8,(int)(*(uint (*)[4])(native_locals+8)));
  if (uVar9 != 0) {
    uVar9 = 0;
    do {
      (*h1_gui->api_864)((*(uint (*)[4])(native_locals+8))[uVar9]);
      uVar12 = uVar9 + 1;
      uVar9 = uVar12 & 0xff;
    } while (uVar9 < 4);
    return uVar12;
  }
  game_83c510ac((uchar *)(*(uint (*)[4])(native_locals+24)),'\0',0x18);
  game_83c13578(pcVar10,(int)(*(uint (*)[4])(native_locals+24)));
  uVar9 = 0;
  if (uVar12 == 0) {
LAB_83c39f64:
    bVar2 = false;
  }
  else {
    do {
      uVar6 = game_83c51024((*(uint (*)[4])(native_locals+8))[uVar9]);
      puVar1 = (*(uint (*)[4])(native_locals+24)) + uVar9;
      uVar9 = uVar9 + 1 & 0xff;
      if (uVar6 != *puVar1) goto LAB_83c39f64;
      bVar2 = true;
    } while (uVar9 < uVar12);
  }
  if (bVar2) {
    uVar9 = 0;
    iVar5 = 0;
    while ((*(short (*)[4])(native_locals+0))[0] != *(short *)((int)&DAT_83cc56a0 + iVar5)) {
      uVar9 = uVar9 + 1 & 0xff;
      iVar5 = uVar9 << 4;
      if (0x27 < uVar9) {
        uVar12 = 0;
LAB_83c39fdc:
        do {
          (*h1_gui->api_864)((*(uint (*)[4])(native_locals+8))[uVar12]);
          uVar9 = uVar12 + 1;
          uVar12 = uVar9 & 0xff;
        } while (uVar12 < 4);
        return uVar9;
      }
    }
    uVar12 = 0;
    if (0x27 < uVar9) goto LAB_83c39fdc;
    iVar5 = uVar9 * 0x10;
    cVar3 = -1;
    if ((&DAT_83cc56a2)[iVar5] != -1) {
      cVar3 = (&DAT_83cc56a2)[iVar5] + '\x01';
    }
    (&DAT_83cc56a2)[iVar5] = cVar3;
    game_83c510ac((uchar *)(*(uint (*)[4])(native_locals+24)),'\0',0x18);
    game_83c13578(pcVar11,(int)(*(uint (*)[4])(native_locals+24)));
    if (500 < (*(uint (*)[4])(native_locals+24))[0]) {
      (*(uint (*)[4])(native_locals+24))[0] = 500;
    }
    uVar9 = (uint)(byte)(&DAT_83cc56a2)[iVar5] * 2 - 1;
    if (uVar9 == 0) {
      trap(7);
    }
    game_83c07260(-0x7c3399e0,(*(uint (*)[4])(native_locals+24))[0] / uVar9 & 0xffff);
    if (500 < (*(uint (*)[4])(native_locals+24))[1]) {
      (*(uint (*)[4])(native_locals+24))[1] = 500;
    }
    uVar9 = (uint)(byte)(&DAT_83cc56a2)[iVar5] * 2 - 1;
    if (uVar9 == 0) {
      trap(7);
    }
    game_83c37a80((*(uint (*)[4])(native_locals+24))[1] / uVar9);
    if (((*(uint (*)[4])(native_locals+24))[2] != 0) && ((&DAT_83cc56a2)[iVar5] == '\x01')) {
      uVar9 = game_83c1d154((*(uint (*)[4])(native_locals+24))[2] & 0xffff);
      game_83c493a0((ushort)uVar9);
    }
    if (((*(uint (*)[4])(native_locals+24))[3] != 0) && ((&DAT_83cc56a2)[iVar5] == '\x01')) {
      uVar9 = game_83c1d154((*(uint (*)[4])(native_locals+24))[3] & 0xffff);
      game_83c493a0((ushort)uVar9);
    }
    if ((*(int *)(native_locals+40)) != 0) {
      uVar12 = 0;
      uVar9 = (uint)(byte)(&DAT_83cc56a2)[iVar5] * 2 - 1;
      if (uVar9 == 0) {
        trap(7);
      }
      uVar9 = (*(uint *)(native_locals+44)) / uVar9 & 0xff;
      if (uVar9 != 0) {
        do {
          game_83c493a0((ushort)(*(int *)(native_locals+40)));
          uVar12 = uVar12 + 1 & 0xff;
        } while (uVar12 < uVar9);
        uVar9 = 0;
        goto LAB_83c39f74;
      }
    }
  }
  uVar9 = 0;
LAB_83c39f74:
  do {
    (*h1_gui->api_864)((*(uint (*)[4])(native_locals+8))[uVar9]);
    uVar12 = uVar9 + 1;
    uVar9 = uVar12 & 0xff;
  } while (uVar9 < 4);
  return uVar12;
}
