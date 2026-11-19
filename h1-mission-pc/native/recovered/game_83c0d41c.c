#include "recovered.h"

uint game_83c0d41c(int param_1)

{
  int in_v0;
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;

  iVar1 = in_v0 + param_1;
  iVar4 = iVar1 * 8;
  uVar3 = (uint)(byte)(&DAT_83caa9d3)[iVar4];
  iVar2 = iVar4 + uVar3 * 0x48;
  if (*(short *)(&DAT_83caaa02 + iVar2) == 0) {
    *(undefined2 *)(&DAT_83caaa02 + iVar2) = 1;
    uVar3 = (uint)(byte)(&DAT_83caa9d3)[iVar4];
  }
  (&DAT_83caaa06)[iVar4 + uVar3 * 0x48] = 1;
  (&DAT_83caaa04)[iVar4 + (uint)(byte)(&DAT_83caa9d3)[iVar4] * 0x48] = 0;
  (&DAT_83caaa05)[iVar4 + (uint)(byte)(&DAT_83caa9d3)[iVar4] * 0x48] = 0;
  if (((&DAT_83caa9e5)[iVar4] & 8) == 0) {
    (&DAT_83caa9e5)[iVar4] = 8;
    (&DAT_83caa9dd)[iVar4] = 4;
    (&DAT_83caa9e9)[iVar4] = 1;
    (&DAT_83caa9e4)[iVar4] = 1;
  }
  if ((&DAT_83caa9e4)[iVar4] == '\0') {
    if ((&DAT_83caa9dd)[iVar4] == '\x04') {
      (&DAT_83caaa06)[iVar4 + (uint)(byte)(&DAT_83caa9d3)[iVar4] * 0x48] = 2;
      game_83c265a8((int)(&DAT_83caaa00 + (uint)(byte)(&DAT_83caa9d3)[iVar4] * 0x24 + iVar1 * 4),
                   (&DAT_83caa9f0)[iVar1 * 4],(&DAT_83caa9f2)[iVar1 * 4],(&DAT_83caa9e6)[iVar4],
                   (int)(&DAT_83caa9b0 + iVar1 * 4));
      (&DAT_83caa9d2)[iVar4] = 0;
      iVar1 = iVar4 + (uint)(byte)(&DAT_83caa9d3)[iVar4] * 0x48;
      if ((&DAT_83caaa2e)[iVar1] == '\0') {
        (&DAT_83caa9e9)[iVar4] = 1;
        (&DAT_83caa9e1)[iVar4] = 3;
        (&DAT_83caa9e5)[iVar4] = 2;
        (&DAT_83caa9dd)[iVar4] = 0;
      }
      else {
        if ((&DAT_83caaa31)[iVar1] == '\x03') {
          (&DAT_83caa9e5)[iVar4] = 2;
        }
        (&DAT_83caa9e1)[iVar4] = 3;
      }
    }
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
    (&DAT_83caa9e4)[iVar4] = (&DAT_83caa9e4)[iVar4] + -1;
  }
  return uVar3;
}
