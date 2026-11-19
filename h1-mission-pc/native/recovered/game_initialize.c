#include "recovered.h"

uint game_initialize(void)

{
  H1ResourceApi **ppHVar1;
  uint uVar2;

  ppHVar1 = &h1_resources;
  do {
    *(undefined1 *)ppHVar1 = 0;
    ppHVar1 = (H1ResourceApi **)((int)ppHVar1 + 1);
  } while (ppHVar1 != (H1ResourceApi **)&UNK_83cdf8b1);
  h1_gui = DAT_83c00004;
  h1_files = DAT_83c00008;
  DAT_83c793a0 = DAT_83c00010;
  h1_system = DAT_83c0000c;
  h1_resources = DAT_83c00014;
  (*DAT_83c00014->api_94)(0x83c6a2d0,0x83c00000);
  (*h1_resources->api_94)(0x83c6a2ec,(uint)h1_gui);
  (*h1_resources->api_94)(0x83c6a30c,(uint)h1_files);
  (*h1_resources->api_94)(0x83c6a32c,(uint)h1_system);
  (*h1_resources->api_94)(0x83c6a350,DAT_83c793a0);
  uVar2 = (*h1_resources->api_94)(0x83c6a374,(uint)h1_resources);
  return uVar2;
}
