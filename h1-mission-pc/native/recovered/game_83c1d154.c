#include "recovered.h"

uint game_83c1d154(uint param_1)

{
  bool bVar1;
  uchar *puVar2;
  uint uVar3;
  uchar *puVar4;
  uchar *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int *piVar10;

  uVar7 = param_1 & 0xffff;
  if ((param_1 & 0xc000) != 0) {
    return uVar7;
  }
  if (uVar7 == 0) {
    return 0;
  }
  if (uVar7 - 1 < 15000) {
    if ((&DAT_83cafd40)[uVar7] == 0) {
      (*h1_gui->api_944)(DAT_83c7946c,uVar7 * 0xc - 0xc,0);
      (*h1_gui->api_940)(0x83cc1070,0xc,1,DAT_83c7946c);
      puVar2 = (uchar *)0x0;
      if (DAT_83cc1078 == 0) goto LAB_83c1d1d0;
      uVar8 = resource_allocate(DAT_83cc1078 + 1);
      (&DAT_83cafd40)[uVar7] = uVar8;
      if (uVar8 == 0) goto LAB_83c1d4d0;
      resource_read(uVar7,DAT_83cc1074,DAT_83cc1078);
    }
    puVar2 = (uchar *)(&DAT_83cafd40)[uVar7];
    if (puVar2 != (uchar *)0x0) goto LAB_83c1d1d0;
  }
LAB_83c1d4d0:
  puVar2 = (uchar *)0x0;
LAB_83c1d1d0:
  uVar8 = uVar7;
  if (((((puVar2 != (uchar *)0x0) && (*puVar2 == '\x01')) && (puVar2[1] != '\x06')) &&
      (puVar2[0x11] == '\x01')) &&
     ((*(short *)(puVar2 + 0x40) != 0 || (*(short *)(puVar2 + 0x4c) != 0)))) {
    uVar3 = game_83c41214(-0x7c33f040,100);
    uVar8 = 0;
    if (uVar3 != 0) {
      puVar4 = (uchar *)(*h1_gui->api_860)(0x56);
      puVar5 = (uchar *)0x0;
      if (puVar4 != (uchar *)0x0) {
        game_83c510ac(puVar4,'\0',0x56);
        puVar5 = puVar4;
      }
      (&DAT_83cc5920)[uVar3] = puVar5;
      piVar10 = &DAT_83cc5920 + uVar3;
      uVar8 = 0;
      if ((uchar *)*piVar10 != (uchar *)0x0) {
        game_83c510d4((uchar *)*piVar10,puVar2,0x14);
        game_83c510d4((uchar *)(*piVar10 + 0x14),puVar2 + 0x14,0x2c);
        iVar9 = *piVar10;
        bVar1 = *(short *)(iVar9 + 0x22) < 0;
        if (bVar1) {
          uVar8 = game_83c1d568((uint)*(ushort *)(puVar2 + 0x40),(uint)*(ushort *)(puVar2 + 0x4c),
                               (uint)*(byte *)(iVar9 + 0x22));
          *(short *)(iVar9 + 0x22) = (short)uVar8;
          iVar9 = *piVar10;
        }
        uVar8 = (uint)bVar1;
        if (*(short *)(iVar9 + 0x24) < 0) {
          uVar6 = game_83c1d568((uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x40),
                               (uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x4c),
                               (uint)*(byte *)(iVar9 + 0x24));
          *(short *)(iVar9 + 0x24) = (short)uVar6;
          iVar9 = *piVar10;
          uVar8 = uVar8 + 1;
        }
        if (*(short *)(iVar9 + 0x26) < 0) {
          uVar6 = game_83c1d568((uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x40),
                               (uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x4c),
                               (uint)*(byte *)(iVar9 + 0x26));
          *(short *)(iVar9 + 0x26) = (short)uVar6;
          iVar9 = *piVar10;
          uVar8 = uVar8 + 1;
        }
        if (*(short *)(iVar9 + 0x2c) < 0) {
          uVar6 = game_83c1d568((uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x40),
                               (uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x4c),
                               (uint)*(byte *)(iVar9 + 0x2c));
          *(short *)(iVar9 + 0x2c) = (short)uVar6;
          iVar9 = *piVar10;
          uVar8 = uVar8 + 1;
        }
        if (*(short *)(iVar9 + 0x2e) < 0) {
          uVar6 = game_83c1d568((uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x40),
                               (uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x4c),
                               (uint)*(byte *)(iVar9 + 0x2e));
          *(short *)(iVar9 + 0x2e) = (short)uVar6;
          iVar9 = *piVar10;
          uVar8 = uVar8 + 1;
        }
        if (*(short *)(iVar9 + 0x38) < 0) {
          uVar6 = game_83c1d568((uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x40),
                               (uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x4c),
                               (uint)*(byte *)(iVar9 + 0x38));
          *(short *)(iVar9 + 0x38) = (short)uVar6;
          iVar9 = *piVar10;
          uVar8 = uVar8 + 1;
        }
        if ((*(short *)(iVar9 + 0x3a) < 0) && (uVar8 < 6)) {
          uVar8 = game_83c1d568((uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x40),
                               (uint)*(ushort *)(puVar2 + uVar8 * 2 + 0x4c),
                               (uint)*(byte *)(iVar9 + 0x3a));
          *(short *)(iVar9 + 0x3a) = (short)uVar8;
        }
        game_83c41270(-0x7c33f040,uVar3);
        uVar8 = uVar3 & 0xffff | 0xc000;
        if (uVar7 != 0) {
          uVar3 = (&DAT_83cafd40)[uVar7];
          if (uVar3 != 0) {
            (*h1_gui->api_864)(uVar3);
            (&DAT_83cafd40)[uVar7] = 0;
          }
        }
      }
    }
  }
  return uVar8;
}
