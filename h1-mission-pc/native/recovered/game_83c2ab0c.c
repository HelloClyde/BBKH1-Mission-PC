#include "recovered.h"

uint game_83c2ab0c(int param_1,int param_2,int param_3)

{
  short sVar1;
  ushort uVar2;
  int iVar3;

  if (param_2 == 0) {
    iVar3 = *(int *)(param_1 + 0x1c);
    if (*(char *)(iVar3 + 0xd) != '\x01') {
      switch(*(undefined1 *)(iVar3 + 0xe)) {
      default:
        return 0;
      case 1:
        goto switchD_83c2ad20_caseD_1;
      case 2:
        if (*(char *)(param_1 + 0x16) == '\0') {
          *(undefined1 *)(param_1 + 0x16) = 1;
          *(short *)(param_3 + 0x16) = *(short *)(param_3 + 0x16) + *(short *)(iVar3 + 0x1a);
        }
        if ((int)(*(byte *)(iVar3 + 0x38) - 1) <= (int)(uint)*(byte *)(param_1 + 0x12)) {
          if (*(char *)(param_1 + 0x16) == '\x01') {
            *(undefined1 *)(param_1 + 0x16) = 0;
            *(short *)(param_3 + 0x16) = *(short *)(param_3 + 0x16) - *(short *)(iVar3 + 0x1a);
            return 0;
          }
          return 0;
        }
        return 0;
      case 4:
        uVar2 = *(short *)(param_3 + 0x18) + *(short *)(iVar3 + 0x1a);
        *(ushort *)(param_3 + 0x18) = uVar2;
        if (uVar2 <= *(ushort *)(param_3 + 0x20)) {
          return 0;
        }
        *(ushort *)(param_3 + 0x18) = *(ushort *)(param_3 + 0x20);
        return 0xfe;
      case 5:
        *(short *)(param_3 + 0x1a) = *(short *)(param_3 + 0x1a) + *(short *)(iVar3 + 0x1a);
        return 0;
      case 6:
        *(short *)(param_3 + 0x1c) = *(short *)(param_3 + 0x1c) + *(short *)(iVar3 + 0x1a);
        return 0;
      }
    }
    game_83c0bed8(*(uint *)(param_1 + 0x20),param_3,*(short *)(iVar3 + 0x1a),100);
    sVar1 = *(short *)(param_3 + 0x18);
  }
  else {
    iVar3 = *(int *)(param_1 + 0x1c);
    if (*(char *)(iVar3 + 0xd) != '\x01') {
      switch(*(undefined1 *)(iVar3 + 0xe)) {
      default:
        return 0;
      case 1:
        if (*(char *)(param_1 + 0x16) == '\0') {
          *(undefined1 *)(param_1 + 0x16) = 1;
          *(short *)(param_2 + 0x52) = *(short *)(param_2 + 0x52) + *(short *)(iVar3 + 0x1a);
        }
        if ((int)(*(byte *)(iVar3 + 0x38) - 1) <= (int)(uint)*(byte *)(param_1 + 0x12)) {
          if (*(char *)(param_1 + 0x16) != '\x01') {
            return 0;
          }
          *(undefined1 *)(param_1 + 0x16) = 0;
          *(short *)(param_2 + 0x52) = *(short *)(param_2 + 0x52) - *(short *)(iVar3 + 0x1a);
          return 0;
        }
        return 0;
      case 2:
        goto switchD_83c2ab58_caseD_2;
      case 4:
        uVar2 = *(short *)(param_2 + 0x5a) + *(short *)(iVar3 + 0x1a);
        *(ushort *)(param_2 + 0x5a) = uVar2;
        if (uVar2 <= *(ushort *)(param_2 + 0x6c)) {
          return 0;
        }
        *(ushort *)(param_2 + 0x5a) = *(ushort *)(param_2 + 0x6c);
        return 0xfe;
      case 5:
        uVar2 = *(short *)(param_2 + 0x5c) + *(short *)(iVar3 + 0x1a);
        *(ushort *)(param_2 + 0x5c) = uVar2;
        if (uVar2 <= *(ushort *)(param_2 + 0x6e)) {
          return 0;
        }
        *(ushort *)(param_2 + 0x5c) = *(ushort *)(param_2 + 0x6e);
        return 0xfe;
      case 6:
        uVar2 = *(short *)(param_2 + 0x5e) + *(short *)(iVar3 + 0x1a);
        *(ushort *)(param_2 + 0x5e) = uVar2;
        if (uVar2 <= *(ushort *)(param_2 + 0x70)) {
          return 0;
        }
        *(ushort *)(param_2 + 0x5e) = *(ushort *)(param_2 + 0x70);
        return 0xfe;
      }
    }
    game_83c0d0c8(*(uint *)(param_1 + 0x20),param_2,*(short *)(iVar3 + 0x1a),100);
    sVar1 = *(short *)(param_2 + 0x5a);
  }
  if (sVar1 != 0) {
    return 0;
  }
  return 0xfe;
switchD_83c2ad20_caseD_1:
  if (*(char *)(param_1 + 0x16) == '\0') {
    *(undefined1 *)(param_1 + 0x16) = 1;
    *(short *)(param_3 + 0x14) = *(short *)(param_3 + 0x14) + *(short *)(iVar3 + 0x1a);
  }
  if ((int)(*(byte *)(iVar3 + 0x38) - 1) <= (int)(uint)*(byte *)(param_1 + 0x12)) {
    if (*(char *)(param_1 + 0x16) == '\x01') {
      *(undefined1 *)(param_1 + 0x16) = 0;
      *(short *)(param_3 + 0x14) = *(short *)(param_3 + 0x14) - *(short *)(iVar3 + 0x1a);
      return 0;
    }
    return 0;
  }
  return 0;
switchD_83c2ab58_caseD_2:
  if (*(char *)(param_1 + 0x16) == '\0') {
    *(undefined1 *)(param_1 + 0x16) = 1;
    *(short *)(param_2 + 0x58) = *(short *)(param_2 + 0x58) + *(short *)(iVar3 + 0x1a);
  }
  if ((int)(*(byte *)(iVar3 + 0x38) - 1) <= (int)(uint)*(byte *)(param_1 + 0x12)) {
    if (*(char *)(param_1 + 0x16) == '\x01') {
      *(undefined1 *)(param_1 + 0x16) = 0;
      *(short *)(param_2 + 0x58) = *(short *)(param_2 + 0x58) - *(short *)(iVar3 + 0x1a);
      return 0;
    }
    return 0;
  }
  return 0;
}
