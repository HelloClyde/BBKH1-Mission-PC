#include "recovered.h"

uint game_83c0d654(void)

{
  undefined2 uVar1;
  bool bVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  int iVar7;
  ushort uVar8;
  ushort *puVar9;
  uint uVar10;
  uint uVar11;

  uVar11 = 0;
  game_83c0733c(-0x7c3399e0);
  uVar10 = 0;
  DAT_83c793f5 = '\0';
  DAT_83c79458 = 0;
  iVar7 = 0;
  do {
    puVar9 = (ushort *)((int)&DAT_83caa792 + iVar7);
    bVar6 = DAT_83c79458;
    if ((*puVar9 != 0) &&
       (pcVar3 = (char *)game_83c1dff4((uint)*puVar9), bVar6 = DAT_83c79458, pcVar3 != (char *)0x0))
    {
      if (*pcVar3 == '\x04') {
        uVar11 = uVar11 + 1 & 0xff;
        bVar6 = DAT_83c79458 + 1;
        bVar2 = 4 < DAT_83c79458;
        if (uVar10 != uVar11 - 1) {
          uVar1 = *(undefined2 *)((int)&DAT_83caa790 + iVar7);
          *(ushort *)(&UNK_83caa78e + uVar11 * 4) = *puVar9;
          *(undefined2 *)(&UNK_83caa78c + uVar11 * 4) = uVar1;
          *puVar9 = 0;
          *(undefined2 *)((int)&DAT_83caa790 + iVar7) = 0;
        }
        if (bVar2) {
          DAT_83c793f5 = DAT_83c793f5 + '\x01';
          bVar6 = DAT_83c79458;
        }
      }
      else {
        *puVar9 = 0;
        *(undefined2 *)((int)&DAT_83caa790 + iVar7) = 0;
        bVar6 = DAT_83c79458;
      }
    }
    DAT_83c79458 = bVar6;
    uVar10 = uVar10 + 1 & 0xff;
    iVar7 = uVar10 << 2;
  } while (uVar10 < 0x14);
  uVar10 = game_83c67e00();
  if (DAT_83cc6624 + 1 == 0) {
    trap(7);
  }
  iVar7 = game_83c67de0((int)uVar10 % (DAT_83cc6624 + 1));
  uVar10 = (uint)DAT_83c793c4;
  DAT_83cc667e = DAT_83cc6690 >> 1;
  DAT_83cc667a = DAT_83cc668c >> 1;
  DAT_83cc667c = DAT_83cc668e >> 1;
  DAT_83cc6624 = DAT_83cc6624 - iVar7;
  game_83c15bf8();
  game_83c15cd8();
  iVar4 = (int)(uVar10 - 1) >> 0x1f;
  iVar7 = (int)(uVar10 - 1) / 0x14 + iVar4;
  iVar5 = iVar7 - iVar4;
  uVar8 = 0xfa6;
  if (iVar5 != 1) {
    if (iVar5 < 2) {
      uVar8 = 100;
      if (iVar7 == iVar4) goto LAB_83c0d7a0;
    }
    else {
      uVar8 = 0xfad;
      if ((iVar5 == 2) || (uVar8 = 0xfb4, iVar5 == 3)) goto LAB_83c0d7a0;
    }
    uVar8 = 100;
  }
LAB_83c0d7a0:
  game_83c3b738(uVar8);
  DAT_83c79440 = 1;
  DAT_83c793e8 = uVar8;
  uVar10 = (*h1_system->api_60)();
  return uVar10;
}
