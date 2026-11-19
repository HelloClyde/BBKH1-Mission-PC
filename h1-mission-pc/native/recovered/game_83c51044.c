#include "recovered.h"

uint game_83c51044(uchar *param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uchar *local_res0 [4];

  local_res0[0] = param_1;
  uVar1 = game_83c5111c((uchar *)param_2,(uint *)param_3,(uint *)&LAB_83c51858,(uint)local_res0);
  *local_res0[0] = '\0';
  return uVar1;
}
