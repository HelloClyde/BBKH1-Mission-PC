#include "recovered.h"

uint game_83c317f0(short param_1,short param_2,short param_3,short param_4,uint param_5,uint param_6,
                 uchar param_7)

{
  _Alignas(16) byte native_locals[128];
  uint uVar1;
  int iVar2;
  int iVar3;
  ushort uVar4;
  uint uVar5;
  ushort *puVar6;















  if (((int)param_1 != (int)param_3) || (uVar5 = 0, (int)param_2 != (int)param_4)) {
    uVar1 = game_83c32844(param_3,(int)param_4);
    uVar5 = 0;
    if (uVar1 != 0) {
      game_83c510ac(&DAT_83cdd040,'\0',0x2714);
      game_83c510ac(&DAT_83cbe7c0,'\0',0x2714);
      game_83c510ac((uchar *)&(*(short *)(native_locals+0)),'\0',0x14);
      game_83c510ac((uchar *)&(*(short *)(native_locals+24)),'\0',0x14);
      (*(short *)(native_locals+24)) = param_3;
      (*(short *)(native_locals+26)) = param_4;
      game_83c2c598((int)param_3,param_4,&(*(short *)(native_locals+28)),(*(short (*)[9])(native_locals+30)));
      (*(short *)(native_locals+0)) = param_1;
      (*(short *)(native_locals+2)) = param_2;
      game_83c2c598((int)param_1,param_2,&(*(short *)(native_locals+4)),&(*(short *)(native_locals+6)));
      (*(short *)(native_locals+8)) = 0;
      iVar2 = game_83c67de0((int)(*(short *)(native_locals+28)) - (int)(*(short *)(native_locals+4)));
      iVar3 = game_83c67de0((int)(*(short (*)[9])(native_locals+30))[0] - (int)(*(short *)(native_locals+6)));
      (*(short *)(native_locals+10)) = ((short)(iVar2 >> 3) + (short)(iVar3 >> 2)) * 4;
      (*(short *)(native_locals+12)) = (*(short *)(native_locals+8)) + (*(short *)(native_locals+10));
      (*(undefined2 *)(native_locals+16)) = 0;
      (*(undefined2 *)(native_locals+18)) = 0;
      uVar5 = 0;
      if (DAT_83cdf750 < 500) {
        game_83c510d4(&DAT_83cdd040 + (uint)DAT_83cdf750 * 0x14,(uchar *)&(*(short *)(native_locals+0)),0x14);
        (&DAT_83cdd04e)[(uint)DAT_83cdf750 * 0x14] = 1;
        DAT_83cdf750 = DAT_83cdf750 + 1;
        uVar1 = game_83c31ef8((ushort *)&DAT_83cdd040,(uint)&(*(short *)(native_locals+24)));
        uVar5 = 0;
        if (uVar1 != 0) {
          uVar5 = game_83c31e10(0,(*(short *)(native_locals+28)),(*(short (*)[9])(native_locals+30))[0],-0x7c322fc0);
          if (uVar5 == 0xffff) {
            game_83c510d4((uchar *)(*(ushort (*)[12])(native_locals+48)),&DAT_83cdd040,0x14);
            uVar5 = 0;
            if (DAT_83cdf750 != 0) {
              DAT_83cdf750 = DAT_83cdf750 - 1;
              game_83c510d4(&DAT_83cdd040,&DAT_83cdd040 + (uint)DAT_83cdf750 * 0x14,0x14);
              game_83c510ac(&DAT_83cdd040 + (uint)DAT_83cdf750 * 0x14,'\0',0x14);
              uVar1 = (uint)DAT_83cc0ed0;
              (&DAT_83cdd04e)[(uint)DAT_83cdf750 * 0x14] = 0;
              uVar5 = 0;
              if (uVar1 < 500) {
                game_83c510d4(&DAT_83cbe7c0 + uVar1 * 0x14,(uchar *)(*(ushort (*)[12])(native_locals+48)),0x14);
                (&DAT_83cbe7ce)[(uint)DAT_83cc0ed0 * 0x14] = 1;
                DAT_83cc0ed0 = DAT_83cc0ed0 + 1;
                while( true ) {
                  uVar5 = game_83c31d48(-0x7c322fc0);
                  puVar6 = (ushort *)(&DAT_83cdd040 + uVar5 * 0x14);
                  if (DAT_83cdf750 == 0) break;
                  if (uVar5 == 0xffff) {
                    return 0;
                  }
                  uVar1 = game_83c31ef8(puVar6,(uint)&(*(short *)(native_locals+24)));
                  if (uVar1 == 0) {
                    return 0;
                  }
                  uVar1 = game_83c31e10(0,(*(short *)(native_locals+28)),(*(short (*)[9])(native_locals+30))[0],-0x7c322fc0);
                  if (uVar1 != 0xffff) {
                    uVar5 = game_83c329bc(&(*(short *)(native_locals+0)),(int)(&DAT_83cdd040 + uVar1 * 0x14),
                                         (ushort *)param_5,(uchar *)param_6,param_7);
                    if (uVar5 == 0) {
                      return 0;
                    }
                    return 1;
                  }
                  game_83c510d4((uchar *)(*(ushort (*)[12])(native_locals+48)),(uchar *)puVar6,0x14);
                  uVar4 = DAT_83cdf750 - 1;
                  if (DAT_83cdf750 <= uVar5) {
                    return 0;
                  }
                  DAT_83cdf750 = uVar4;
                  game_83c510d4((uchar *)puVar6,&DAT_83cdd040 + (uint)uVar4 * 0x14,0x14);
                  game_83c510ac(&DAT_83cdd040 + (uint)DAT_83cdf750 * 0x14,'\0',0x14);
                  uVar5 = (uint)DAT_83cc0ed0;
                  (&DAT_83cdd04e)[(uint)DAT_83cdf750 * 0x14] = 0;
                  if (499 < uVar5) {
                    return 0;
                  }
                  game_83c510d4(&DAT_83cbe7c0 + uVar5 * 0x14,(uchar *)(*(ushort (*)[12])(native_locals+48)),0x14);
                  (&DAT_83cbe7ce)[(uint)DAT_83cc0ed0 * 0x14] = 1;
                  DAT_83cc0ed0 = DAT_83cc0ed0 + 1;
                  game_83c323f8((*(ushort (*)[12])(native_locals+48)));
                }
                uVar5 = 0;
              }
            }
          }
          else {
            uVar5 = game_83c329bc(&(*(short *)(native_locals+0)),(int)(&DAT_83cdd040 + uVar5 * 0x14),(ushort *)param_5,
                                 (uchar *)param_6,param_7);
            uVar5 = (uint)(uVar5 != 0);
          }
        }
      }
    }
  }
  return uVar5;
}
