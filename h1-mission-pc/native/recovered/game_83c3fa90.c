#include "recovered.h"

uint game_83c3fa90(int param_1,uint param_2,uint param_3,uint param_4)

{
  _Alignas(16) byte native_locals[64];
  short sVar1;
  ushort uVar2;
  uint uVar3;
  undefined2 extraout_var;
  int iVar4;
  uint uVar5;
  uint uVar6;


  uVar5 = param_3 & 0xffff;
  uVar6 = 0;
  uVar3 = 0;
  if (uVar5 < (param_2 & 0xffff)) {
    uVar3 = uVar5 << 2;
    do {
      sVar1 = ((undefined2 *)(uVar3 + param_1))[1];
      if (sVar1 != 0) {
        uVar2 = game_83c48e28(sVar1);
        if (CONCAT22(extraout_var,uVar2) != 0xffff) {
          resource_draw(CONCAT22(extraout_var,uVar2),DAT_83c6ac48 + (&DAT_83c6ac50)[uVar6 * 2],
                       DAT_83c6ac4a + (&DAT_83c6ac52)[uVar6 * 2],0x2f,0x2f,0,0,param_4,1);
          game_83c510ac((*(uchar (*)[8])(native_locals+0)),'\0',5);
          (*h1_gui->api_880)((uint)*(undefined2 *)(uVar3 + param_1),(uint)(*(uchar (*)[8])(native_locals+0)),10);
          uVar2 = (&DAT_83c6ac50)[uVar6 * 2];
          uVar3 = (uint)DAT_83c6ac48;
          iVar4 = game_83c50d94((char *)(*(uchar (*)[8])(native_locals+0)));
          (*h1_gui->api_914)((int)((uVar3 + uVar2 + (2 - iVar4) * 6 + 0x14) * 0x10000) >> 0x10,
                             (int)(((uint)DAT_83c6ac4a + (uint)(ushort)(&DAT_83c6ac52)[uVar6 * 2] +
                                   0x14) * 0x10000) >> 0x10,(uint)(*(uchar (*)[8])(native_locals+0)),param_4,1);
        }
      }
      uVar6 = uVar6 + 1 & 0xffff;
      uVar5 = uVar5 + 1 & 0xffff;
      uVar3 = 0;
    } while ((uVar6 < 0x12) && (uVar3 = uVar5 << 2, uVar5 < (param_2 & 0xffff)));
  }
  return uVar3;
}
