#include "recovered.h"

uint game_83c3b960(int param_1,short param_2)

{
  uint uVar1;
  H1SystemApi_5c *pHVar2;
  int iVar3;
  byte bVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  int iVar8;

  bVar4 = *(byte *)(param_1 + 10);
  iVar7 = (int)param_2;
  if (6 < bVar4) {
    return 0;
  }
  uVar1 = (uint)bVar4 * 4;
  switch(bVar4) {
  case 0:
  case 3:
    break;
  case 2:
    iVar8 = *(int *)(param_1 + 0x10);
    if (*(char *)(iVar8 + 9) == '\0') {
      return 0;
    }
    if (*(byte *)(iVar8 + 0x21) != 0) {
      return (uint)*(byte *)(iVar8 + 0x21);
    }
    iVar7 = (iVar7 % 0x15) * 0x10000 >> 0x10;
    if (iVar7 - 3U < 8) {
      if ((iVar7 == 3) || (iVar7 == 7)) {
        uVar1 = (uint)DAT_83c793fe;
        iVar7 = (uVar1 * 9 + (uint)(DAT_83c79260 >> 2)) * 0x20;
        piVar5 = (int *)(&DAT_83c79670 + iVar7);
        if ((piVar5 != (int *)0x0) && ((*piVar5 != 0 && (*(int *)(&DAT_83c79674 + iVar7) != 0)))) {
          (*h1_system->api_50)((uint)piVar5);
          uVar1 = (uint)DAT_83c793fe;
        }
        iVar7 = (uVar1 * 9 + (uint)(DAT_83c79260 >> 2)) * 0x20;
        piVar5 = (int *)(&DAT_83c79670 + iVar7);
        if (piVar5 == (int *)0x0) {
          piVar5 = (int *)0x0;
          pHVar2 = h1_system->api_5c;
          uVar1 = 0;
          uVar6 = 0;
LAB_83c3bb04:
          (*pHVar2)(2,(uint)piVar5,uVar1,uVar6);
          goto LAB_83c3ba0c;
        }
        bVar4 = DAT_83c79260 + 1;
        if ((*piVar5 != 0) && (*(int *)(&DAT_83c79674 + iVar7) != 0)) {
          uVar1 = 1;
          pHVar2 = h1_system->api_5c;
          uVar6 = 1;
          goto LAB_83c3bb04;
        }
      }
      else {
LAB_83c3ba0c:
        bVar4 = DAT_83c79260 + 1;
      }
      uVar1 = 1;
      DAT_83c79260 = bVar4;
      if (0xf < bVar4) {
        DAT_83c79260 = 1;
      }
    }
    else if (iVar7 == 0x13) {
      uVar1 = DAT_83cc66ca & 0x10;
      if ((DAT_83cc66ca & 0x10) != 0) {
        uVar1 = (uint)DAT_83c793fe;
        piVar5 = (int *)(&DAT_83c79710 + uVar1 * 0x120);
        iVar7 = uVar1 << 3;
        if ((piVar5 != (int *)0x0) && (iVar7 = uVar1 << 3, *piVar5 != 0)) {
          if (*(int *)(&DAT_83c79714 + uVar1 * 0x120) != 0) {
            (*h1_system->api_50)((uint)piVar5);
            uVar1 = (uint)DAT_83c793fe;
          }
          iVar7 = uVar1 << 3;
        }
        piVar5 = (int *)(&DAT_83c79710 + (iVar7 + uVar1) * 0x20);
        goto LAB_83c3bbd8;
      }
    }
    else {
      uVar1 = 0x14;
      if (iVar7 < 0x14) {
        uVar1 = 0xb;
        if (iVar7 == 0xb) {
          uVar1 = (uint)DAT_83c793fe;
          piVar5 = (int *)(&DAT_83c796f0 + uVar1 * 0x120);
          iVar7 = uVar1 << 3;
          if ((piVar5 != (int *)0x0) && (iVar7 = uVar1 << 3, *piVar5 != 0)) {
            if (*(int *)(&DAT_83c796f4 + uVar1 * 0x120) != 0) {
              (*h1_system->api_50)((uint)piVar5);
              uVar1 = (uint)DAT_83c793fe;
            }
            iVar7 = uVar1 << 3;
          }
          piVar5 = (int *)(&DAT_83c796f0 + (iVar7 + uVar1) * 0x20);
LAB_83c3bbd8:
          uVar1 = 0;
          if (piVar5 == (int *)0x0) {
            piVar5 = (int *)0x0;
            pHVar2 = h1_system->api_5c;
            uVar6 = 0;
LAB_83c3bc0c:
            uVar1 = (*pHVar2)(2,(uint)piVar5,uVar1,uVar6);
            *(undefined1 *)(iVar8 + 9) = 0;
            return uVar1;
          }
          uVar1 = 0;
          if ((*piVar5 != 0) && (uVar1 = 0, piVar5[1] != 0)) {
            uVar1 = 1;
            pHVar2 = h1_system->api_5c;
            uVar6 = 1;
            goto LAB_83c3bc0c;
          }
        }
      }
      else if (iVar7 == 0x14) {
        uVar1 = (uint)DAT_83c793fe;
        piVar5 = (int *)(&DAT_83c79730 + uVar1 * 0x120);
        iVar7 = uVar1 << 3;
        if ((piVar5 != (int *)0x0) && (iVar7 = uVar1 << 3, *piVar5 != 0)) {
          if (*(int *)(&DAT_83c79734 + uVar1 * 0x120) != 0) {
            (*h1_system->api_50)((uint)piVar5);
            uVar1 = (uint)DAT_83c793fe;
          }
          iVar7 = uVar1 << 3;
        }
        piVar5 = (int *)(&DAT_83c79730 + (iVar7 + uVar1) * 0x20);
        goto LAB_83c3bbd8;
      }
    }
    *(undefined1 *)(iVar8 + 9) = 0;
    break;
  case 6:
    iVar8 = *(int *)(param_1 + 0x10);
    if (*(char *)(iVar8 + 0xd) == '\0') {
      return 0;
    }
    if (*(char *)(iVar8 + 0xb) == '\x03') {
      iVar7 = (iVar7 % 0x11) * 0x10000 >> 0x10;
      if (iVar7 == 8) goto LAB_83c3be98;
      iVar3 = 0x10;
      if (iVar7 < 9) goto LAB_83c3be04;
LAB_83c3be88:
      uVar1 = 2;
      if (iVar7 == iVar3) {
        uVar6 = (uint)*(ushort *)(iVar8 + 0x18);
        goto LAB_83c3be70;
      }
LAB_83c3be0c:
      *(undefined1 *)(iVar8 + 0xd) = 0;
    }
    else {
      iVar3 = iVar7 + 7;
      if (-1 < iVar7) {
        iVar3 = iVar7;
      }
      iVar7 = (iVar7 + (iVar3 >> 3) * -8) * 0x10000 >> 0x10;
      if (iVar7 == 4) {
LAB_83c3be98:
        uVar1 = game_83c67e00();
        iVar7 = game_83c67de0((int)uVar1 % 100);
        uVar1 = 1;
        if (0x31 < iVar7) {
LAB_83c3be64:
          *(undefined1 *)(iVar8 + 0xd) = 0;
          return 0;
        }
        uVar6 = (uint)*(ushort *)(iVar8 + 0x18);
      }
      else {
        iVar3 = 7;
        if (4 < iVar7) goto LAB_83c3be88;
LAB_83c3be04:
        if (iVar7 != 0) goto LAB_83c3be0c;
        uVar1 = game_83c67e00();
        iVar7 = game_83c67de0((int)uVar1 % 100);
        uVar1 = 0;
        if (4 < iVar7) goto LAB_83c3be64;
        uVar6 = (uint)*(ushort *)(iVar8 + 0x18);
      }
LAB_83c3be70:
      game_83c3bf3c(uVar6,uVar1,&DAT_83c793c6,'\0');
      *(undefined1 *)(iVar8 + 0xd) = 0;
    }
  default:
    DAT_83c793c6 = DAT_83c793c6 + 1;
    uVar1 = 3;
    if (7 < DAT_83c793c6) {
      DAT_83c793c6 = 3;
      return 3;
    }
  }
  return uVar1;
}
