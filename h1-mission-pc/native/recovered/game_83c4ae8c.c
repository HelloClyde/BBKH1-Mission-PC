#include "recovered.h"

uint game_83c4ae8c(int param_1,uint param_2,uint param_3,ushort param_4,ushort param_5)

{
  uint uVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  ushort *puVar5;
  uint uVar6;

  iVar4 = (param_3 & 0xffff) * 4;
  uVar1 = (uint)param_4;
  uVar6 = param_2 & 0xffff;
  if (*(ushort *)(iVar4 + param_1 + 2) != uVar1) {
    uVar3 = game_83c4b1ac(param_1,uVar6,param_4);
    if ((uVar3 + 2 & 0xffff) < 2) {
      return 0;
    }
    iVar4 = uVar3 << 2;
  }
  puVar5 = (ushort *)(iVar4 + param_1);
  uVar3 = 0;
  if (param_5 <= *puVar5) {
    uVar2 = *puVar5 - param_5;
    *puVar5 = uVar2;
    if (uVar2 == 0) {
      uVar3 = game_83c4b200(param_1,uVar6);
      if (uVar3 != 0xffff) {
        uVar6 = uVar3;
      }
      iVar4 = uVar6 * 4 + param_1;
      *(undefined4 *)puVar5 = *(undefined4 *)(iVar4 + -4);
      game_83c510ac((uchar *)(iVar4 + -4),'\0',4);
      if ((param_4 & 0xc000) == 0) {
        uVar6 = game_83c1dff4(uVar1);
        if ((uVar6 != 0) && ((&DAT_83cc1080)[*(ushort *)(uVar6 + 0x12)] != '\0')) {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar6 + 0x12) * 0xc));
          (&DAT_83cc1080)[*(ushort *)(uVar6 + 0x12)] = 0;
        }
        game_83c1e104(uVar1);
        uVar3 = 1;
      }
      else {
        uVar6 = game_83c4b244(param_4);
        uVar3 = 1;
        if (uVar6 == 0) {
          uVar6 = game_83c1dff4(uVar1);
          if ((uVar6 != 0) && ((&DAT_83cc1080)[*(ushort *)(uVar6 + 0x12)] != '\0')) {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar6 + 0x12) * 0xc));
            (&DAT_83cc1080)[*(ushort *)(uVar6 + 0x12)] = 0;
          }
          game_83c1e210(uVar1);
          game_83c42bfc(-0x7c33f040,uVar1 & 0xff);
          uVar3 = 1;
        }
      }
    }
    else {
      uVar3 = 1;
    }
  }
  return uVar3;
}
