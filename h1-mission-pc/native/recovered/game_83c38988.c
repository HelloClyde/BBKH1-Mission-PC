#include "recovered.h"

uint game_83c38988(int param_1,int *param_2)

{
  int iVar1;
  uchar *puVar2;

  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  puVar2 = game_83c510d4((uchar *)&DAT_83c793a8,(uchar *)(param_1 + iVar1 + 1),2);
  *param_2 = *param_2 + 2;
  return (uint)puVar2;
}
