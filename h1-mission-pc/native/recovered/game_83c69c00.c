#include "recovered.h"

int game_83c69c00(uint *param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;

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
LAB_83c69ca8:
    if (param_1[1] != 0) {
      return -1;
    }
    return 1;
  }
  if (uVar3 != 4) {
    if (uVar2 != 2) {
      if (uVar3 == 2) goto LAB_83c69ca8;
      uVar2 = param_1[1];
      if (uVar2 == param_2[1]) {
        if ((int)param_1[2] <= (int)param_2[2]) {
          if ((int)param_2[2] <= (int)param_1[2]) {
            if (param_2[3] < param_1[3]) goto LAB_83c69cd4;
            if (param_2[3] <= param_1[3]) {
              return 0;
            }
          }
          if (uVar2 != 0) {
            return 1;
          }
          return -1;
        }
      }
LAB_83c69cd4:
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
