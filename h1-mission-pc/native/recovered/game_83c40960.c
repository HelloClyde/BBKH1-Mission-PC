#include "recovered.h"

uint game_83c40960(int param_1,int param_2,int param_3,uint param_4,uchar param_5,uchar param_6)

{
  ushort uVar1;
  uint *puVar2;
  uchar *puVar3;
  short sVar4;
  undefined2 uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;

  uVar9 = param_4 & 0xffff;
  uVar6 = (uint)param_6;
  if (param_2 == 1) {
    if (param_5 == '\x02') {
      if (uVar6 == 2) {
        iVar7 = *(int *)(uVar9 * 4 + param_3);
        uVar5 = 3;
LAB_83c40ba4:
        iVar8 = uVar9 * 4;
        *(undefined2 *)(iVar7 + 0x2a) = uVar5;
      }
      else if (uVar6 < 3) {
        iVar8 = uVar9 << 2;
        if (uVar6 == 1) {
          puVar2 = (uint *)(uVar9 * 4 + param_3);
          *(undefined2 *)(*puVar2 + 0x2a) = 2;
          goto LAB_83c409a0;
        }
      }
      else {
        iVar8 = uVar9 << 2;
        if (uVar6 == 3) {
          iVar7 = *(int *)(uVar9 * 4 + param_3);
          uVar5 = 4;
          goto LAB_83c40ba4;
        }
      }
    }
    else if (param_5 < 3) {
      iVar8 = uVar9 * 4;
      if (param_5 == '\x01') {
        if (uVar6 == 2) {
          iVar7 = *(int *)(iVar8 + param_3);
          sVar4 = 8;
        }
        else if (uVar6 < 3) {
          if (uVar6 != 1) goto LAB_83c4099c;
          iVar7 = *(int *)(iVar8 + param_3);
          sVar4 = *(short *)(iVar7 + 0x20) + 1;
        }
        else if (uVar6 == 3) {
          iVar7 = *(int *)(uVar9 * 4 + param_3);
          sVar4 = 9;
        }
        else {
          iVar8 = uVar9 << 2;
          if (uVar6 != 4) goto LAB_83c4099c;
          iVar7 = *(int *)(uVar9 * 4 + param_3);
          sVar4 = 10;
        }
LAB_83c409fc:
        iVar8 = uVar9 * 4;
        *(short *)(iVar7 + 0x20) = sVar4;
      }
    }
    else {
      iVar8 = uVar9 * 4;
      if (param_5 == '\x03') {
        if (uVar6 == 2) {
          puVar2 = (uint *)(iVar8 + param_3);
          *(undefined2 *)(*puVar2 + 0x36) = 3;
          goto LAB_83c409a0;
        }
        if (uVar6 < 3) {
          if (uVar6 == 1) {
            puVar2 = (uint *)(iVar8 + param_3);
            *(undefined2 *)(*puVar2 + 0x36) = 2;
            goto LAB_83c409a0;
          }
        }
        else {
          iVar8 = uVar9 << 2;
          if (uVar6 == 3) {
            puVar2 = (uint *)(uVar9 * 4 + param_3);
            *(undefined2 *)(*puVar2 + 0x36) = 4;
            goto LAB_83c409a0;
          }
        }
      }
    }
  }
  else if (param_5 == '\x02') {
    iVar8 = uVar9 * 4;
    if (uVar6 - 1 < 3) {
      puVar2 = (uint *)(iVar8 + param_3);
      *(undefined2 *)(*puVar2 + 0x2a) = 1;
      goto LAB_83c409a0;
    }
  }
  else if (param_5 < 3) {
    iVar8 = uVar9 * 4;
    if (param_5 == '\x01') {
      if (uVar6 == 1) {
        uVar1 = *(ushort *)(*(int *)(iVar8 + param_3) + 0x20);
        puVar2 = (uint *)(iVar8 + param_3);
        if (uVar1 < 2) goto LAB_83c409a0;
        *(ushort *)(*(int *)(iVar8 + param_3) + 0x20) = uVar1 - 1;
      }
      else {
        iVar8 = uVar9 * 4;
        if (uVar6 != 0) {
          puVar2 = (uint *)(iVar8 + param_3);
          if (4 < uVar6) goto LAB_83c409a0;
          iVar7 = *(int *)(uVar9 * 4 + param_3);
          sVar4 = 1;
          goto LAB_83c409fc;
        }
      }
    }
  }
  else {
    iVar8 = uVar9 * 4;
    if ((param_5 == '\x03') && (uVar6 - 1 < 3)) {
      puVar2 = (uint *)(iVar8 + param_3);
      *(undefined2 *)(*puVar2 + 0x36) = 1;
      goto LAB_83c409a0;
    }
  }
LAB_83c4099c:
  puVar2 = (uint *)(iVar8 + param_3);
LAB_83c409a0:
  puVar3 = (uchar *)*puVar2;
  if (puVar3[0x40] == '\0') {
    puVar3 = game_83c510d4(puVar3 + 0x40,(uchar *)(param_1 + 0x28),0xc);
  }
  return (uint)puVar3;
}
