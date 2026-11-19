#include "recovered.h"

uint resource_allocate(uint param_1)

{
  uchar *puVar1;
  uchar *puVar2;

  puVar1 = (uchar *)(*h1_gui->api_860)(param_1);
  puVar2 = (uchar *)0x0;
  if (puVar1 != (uchar *)0x0) {
    game_83c510ac(puVar1,'\0',param_1);
    puVar2 = puVar1;
  }
  return (uint)puVar2;
}
