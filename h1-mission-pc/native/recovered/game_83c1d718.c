#include "recovered.h"

uint game_83c1d718(uint param_1)

{
  bool bVar1;

  DAT_83c7946c = (*h1_gui->api_934)(param_1,0x83c6a8f8);
  bVar1 = DAT_83c7946c == 0;
  if (bVar1) {
    DAT_83c793ea = 1;
    (*h1_gui->api_9dc)(0x83c6a8fc,0x83c6a92c,0);
  }
  return (uint)!bVar1;
}
