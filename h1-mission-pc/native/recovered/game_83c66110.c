#include "recovered.h"

int game_83c66110(uchar *param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint local_res8;
  uint local_resc;

  local_res8 = param_3;
  local_resc = param_4;
  iVar1 = game_83c66170(0x4d,(int)param_1,(uchar *)param_2,(int *)&local_res8);
  if (iVar1 < 0) {
    *param_1 = '\0';
  }
  else {
    param_1[iVar1] = '\0';
  }
  return iVar1;
}
