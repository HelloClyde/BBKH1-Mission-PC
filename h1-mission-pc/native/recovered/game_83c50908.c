#include "recovered.h"

ushort * game_83c50908(int param_1,uchar param_2)

{
  switch(param_2) {
  default:
    return (ushort *)0x0;
  case '\x01':
    return (ushort *)(param_1 + 0xb8);
  case '\x02':
    return (ushort *)(param_1 + 0x184);
  case '\v':
    return &DAT_83cc5310;
  case '\f':
    return (ushort *)&DAT_83cc53c6;
  case '\r':
    return (ushort *)&DAT_83cc547c;
  case '\x0e':
    return (ushort *)&DAT_83cc5532;
  case '\x0f':
    return (ushort *)&DAT_83cc55e8;
  }
}
