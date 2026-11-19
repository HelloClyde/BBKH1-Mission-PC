#include "recovered.h"

int game_83c6a140(uint *param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;

  uVar2 = *param_1;
  if (uVar2 < 2) {
    return 1;
  }
  uVar3 = *param_2;
  if (uVar3 < 2) {
    return 1;
  }
  if ((uVar2 == 4) && (uVar3 == 4)) {
    return param_2[1] - param_1[1];
  }
  if (uVar2 == 4) {
LAB_83c6a1e8:
    if (param_1[1] != 0) {
      return -1;
    }
    return 1;
  }
  if (uVar3 != 4) {
    if (uVar2 != 2) {
      if (uVar3 == 2) goto LAB_83c6a1e8;
      uVar2 = param_1[1];
      if (uVar2 == param_2[1]) {
        if ((int)param_1[2] <= (int)param_2[2]) {
          if ((int)param_2[2] <= (int)param_1[2]) {
            uVar4 = param_1[5];
            uVar3 = param_2[5];
            if ((uVar3 < uVar4) || ((uVar4 == uVar3 && (param_2[4] < param_1[4]))))
            goto LAB_83c6a214;
            if (uVar3 <= uVar4) {
              if (uVar3 != uVar4) {
                return 0;
              }
              if (param_2[4] <= param_1[4]) {
                return 0;
              }
            }
          }
          if (uVar2 != 0) {
            return 1;
          }
          return -1;
        }
      }
LAB_83c6a214:
      if (uVar2 != 0) {
        return -1;
      }
      return 1;
    }
    if (uVar3 == 2) {
      return 0;
    }
  }
  iVar1 = 1;
  if (param_2[1] == 0) {
    iVar1 = -1;
  }
  return iVar1;
}
