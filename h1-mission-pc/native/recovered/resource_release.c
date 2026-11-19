#include "recovered.h"

uint resource_release(uint param_1)

{
  uint argument0;

  if (((param_1 & 0xffff) != 0) && (argument0 = (&DAT_83cafd40)[param_1 & 0xffff], argument0 != 0))
  {
    (*h1_gui->api_864)(argument0);
    (&DAT_83cafd40)[param_1 & 0xffff] = 0;
  }
  return 1;
}
