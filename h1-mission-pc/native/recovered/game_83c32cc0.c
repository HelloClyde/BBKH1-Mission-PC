#include "recovered.h"

uint game_83c32cc0(short *param_1,short *param_2,short param_3,short param_4,short param_5,
                 short param_6)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;

  game_83c510ac(&DAT_83cdd040,'\0',0x2714);
  game_83c510ac(&DAT_83cbe7c0,'\0',0x2714);
  game_83c510ac((uchar *)param_1,'\0',0x14);
  game_83c510ac((uchar *)param_2,'\0',0x14);
  *param_2 = param_5;
  param_2[1] = param_6;
  game_83c2c598((int)param_5,param_6,param_2 + 2,param_2 + 3);
  *param_1 = param_3;
  param_1[1] = param_4;
  game_83c2c598((int)param_3,param_4,param_1 + 2,param_1 + 3);
  sVar1 = param_2[2];
  param_1[4] = 0;
  iVar2 = game_83c67de0((int)sVar1 - (int)param_1[2]);
  iVar3 = game_83c67de0((int)param_2[3] - (int)param_1[3]);
  sVar1 = ((short)(iVar2 >> 3) + (short)(iVar3 >> 2)) * 4;
  param_1[6] = param_1[4] + sVar1;
  param_1[5] = sVar1;
  param_1[8] = 0;
  param_1[9] = 0;
  uVar4 = (uint)DAT_83cdf750;
  if (uVar4 < 500) {
    game_83c510d4(&DAT_83cdd040 + uVar4 * 0x14,(uchar *)param_1,0x14);
    (&DAT_83cdd04e)[(uint)DAT_83cdf750 * 0x14] = 1;
    DAT_83cdf750 = DAT_83cdf750 + 1;
  }
  return (uint)(uVar4 < 500);
}
