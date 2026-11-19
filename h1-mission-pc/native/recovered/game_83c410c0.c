#include "recovered.h"

uint game_83c410c0(int param_1,uint param_2,char param_3,char param_4,char param_5)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;

  if (((param_3 != '\0') || (param_4 != '\0')) || (uVar3 = 0, param_5 != '\0')) {
    uVar3 = 0;
    if ((param_2 & 0xffff) != 0) {
      iVar1 = 0;
      do {
        uVar4 = (uint)*(ushort *)(iVar1 + param_1 + 2);
        if (((uVar4 != 0) && (pcVar2 = (char *)game_83c1dff4(uVar4), pcVar2 != (char *)0x0)) &&
           (param_3 != '\0')) {
          if (((param_4 == '\0') && (param_5 == '\0')) && (*pcVar2 == param_3)) {
            return uVar3;
          }
          if (param_3 != '\0') {
            if ((((param_4 != '\0') && (param_5 == '\0')) && (*pcVar2 == param_3)) &&
               (pcVar2[1] == param_4)) {
              return uVar3;
            }
            if (((param_3 != '\0') && (param_4 != '\0')) &&
               (((param_5 != '\0' && ((*pcVar2 == param_3 && (pcVar2[1] == param_4)))) &&
                (pcVar2[2] == param_5)))) {
              return uVar3;
            }
          }
        }
        uVar3 = uVar3 + 1 & 0xffff;
        iVar1 = uVar3 << 2;
      } while (uVar3 < (param_2 & 0xffff));
    }
    uVar3 = 0xffff;
  }
  return uVar3;
}
