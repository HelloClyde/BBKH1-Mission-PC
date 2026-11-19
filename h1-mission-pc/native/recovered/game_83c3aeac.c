#include "recovered.h"

uint game_83c3aeac(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;



  iVar2 = *param_2;
  *param_2 = iVar2 + 1;
  game_83c510d4((uchar *)&(*(undefined2 *)(native_locals+0)),(uchar *)(param_1 + iVar2 + 1),2);
  iVar2 = *param_2;
  *param_2 = iVar2 + 2;
  game_83c510d4((uchar *)(*(undefined2 (*)[3])(native_locals+2)),(uchar *)(param_1 + iVar2 + 2),2);
  pcVar5 = (char *)(param_1 + *param_2 + 2);
  *param_2 = *param_2 + 2;
  iVar2 = game_83c50d94(pcVar5);
  iVar4 = *param_2;
  uVar3 = iVar4 + iVar2 + 1;
  *param_2 = uVar3;
  cVar1 = *(char *)(param_1 + uVar3);
  *param_2 = iVar4 + iVar2 + 2;
  if (cVar1 != '\0') {
    game_83c510ac(&DAT_83c7e7b0,'\0',0x2a);
    game_83c51088(&DAT_83c7e7b0,pcVar5);
    DAT_83c793a6 = (*(undefined2 (*)[3])(native_locals+2))[0];
    DAT_83c793fc = (*(undefined2 *)(native_locals+0));
    iVar2 = game_83c50d94(&DAT_83c7e7b0);
    DAT_83c79456 = (short)iVar2 * 6 + 0x10;
    uVar3 = 1;
    DAT_83c793b0 = 1;
  }
  return uVar3;
}
