#include "recovered.h"

uint game_83c1e0b0(void)

{
  uchar *puVar1;
  uchar *puVar2;

  puVar1 = (uchar *)(*h1_gui->api_860)(0x56);
  puVar2 = (uchar *)0x0;
  if (puVar1 != (uchar *)0x0) {
    game_83c510ac(puVar1,'\0',0x56);
    puVar2 = puVar1;
  }
  return (uint)puVar2;
}
