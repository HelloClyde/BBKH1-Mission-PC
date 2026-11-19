#include "recovered.h"

uint game_83c0bb90(uint param_1)

{
  int iVar1;

  iVar1 = (param_1 & 0xff) * 0x5c;
  (&DAT_83cdc921)[iVar1] = (&DAT_83cdc921)[iVar1] + '\x01';
  return (uint)(&UNK_83cdc918 + iVar1);
}
