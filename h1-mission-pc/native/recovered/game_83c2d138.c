#include "recovered.h"

uint game_83c2d138(uchar param_1,ushort *param_2,ushort *param_3,char param_4)

{
  uint uVar1;
  ushort uVar2;

  *param_2 = 0;
  *param_3 = 0;
  if (param_4 == '\x01') {
    uVar1 = 0xfffffff8;
    if (param_1 != '\x02') {
      if (param_1 < 3 == 0) {
        if (param_1 != '\x04') {
          if (param_1 != '\x06') {
            return 6;
          }
LAB_83c2d1e8:
          uVar1 = 8;
          goto LAB_83c2d19c;
        }
        goto LAB_83c2d198;
      }
      if (param_1 != '\0') {
        return (uint)(param_1 < 3);
      }
LAB_83c2d214:
      uVar1 = 8;
    }
LAB_83c2d218:
    *param_2 = (ushort)uVar1;
    uVar2 = 4;
    goto LAB_83c2d1a4;
  }
  if (param_4 == '\x02') {
    if (param_1 == '\x02') goto LAB_83c2d198;
    uVar2 = 4;
    if (param_1 < 3 != 0) {
      if (param_1 != '\0') {
        return (uint)(param_1 < 3);
      }
      uVar1 = 0xfffffff8;
      goto LAB_83c2d218;
    }
    uVar1 = 8;
    if (param_1 == '\x04') goto LAB_83c2d19c;
    if (param_1 != '\x06') {
      return 6;
    }
    uVar1 = 8;
  }
  else {
    if (param_4 == '\x03') {
      uVar1 = 0xfffffff8;
      if (param_1 == '\x03') goto LAB_83c2d218;
      if (param_1 < 4 != 0) {
        if (param_1 != '\x01') {
          return (uint)(param_1 < 4);
        }
        goto LAB_83c2d214;
      }
      if (param_1 != '\x05') {
        if (param_1 != '\a') {
          return 7;
        }
        goto LAB_83c2d1e8;
      }
LAB_83c2d198:
      uVar1 = 0xfffffff8;
    }
    else {
      if (param_4 != '\x04') {
        return 4;
      }
      uVar1 = 8;
      if (param_1 != '\x03') {
        if (param_1 < 4 == 0) {
          if (param_1 == '\x05') {
            *param_2 = 8;
            *param_3 = 4;
            return 8;
          }
          if (param_1 != '\a') {
            return 7;
          }
          *param_2 = 0xfff8;
          *param_3 = 4;
          return 0xfffffff8;
        }
        if (param_1 != '\x01') {
          return (uint)(param_1 < 4);
        }
        goto LAB_83c2d198;
      }
    }
LAB_83c2d19c:
    uVar2 = 0xfffc;
  }
  *param_2 = (ushort)uVar1;
LAB_83c2d1a4:
  *param_3 = uVar2;
  return uVar1;
}
