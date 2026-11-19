#include "recovered.h"

int game_83c26200(int param_1,short param_2,short param_3,char param_4)

{
  uint uVar1;
  uchar *argument0;
  ushort *puVar2;
  uint uVar3;
  uint uVar4;
  uchar *puVar5;

  uVar1 = (uint)(ushort)param_2;
  uVar4 = 0;
  if (param_4 == '\x01') {
    uVar4 = game_83c263c4(param_1,param_3,'\x01');
  }
  else {
    uVar3 = 0;
    if (param_4 == '\x02') {
      do {
        if (*(ushort *)(uVar3 * 0x48 + param_1 + 0x204) == uVar1) {
          if (0x13 < uVar3) {
            return 0;
          }
          argument0 = (uchar *)(*h1_gui->api_860)(0x48);
          if (argument0 == (uchar *)0x0) {
            return 0;
          }
          game_83c510ac(argument0,'\0',0x48);
          puVar5 = (uchar *)(param_1 + uVar3 * 0x48 + 0x204);
          game_83c510d4(argument0,puVar5,0x48);
          resource_release(uVar1);
          game_83c510ac(puVar5,'\0',0x48);
          uVar4 = game_83c263c4(param_1,param_3,'\x01');
          uVar3 = 0;
          if (uVar4 == 0) {
            game_83c510d4(puVar5,argument0,0x48);
          }
          else {
            do {
              puVar2 = &DAT_83cc52f0 + uVar3;
              uVar3 = uVar3 + 1 & 0xff;
              if (*puVar2 == uVar1) {
                *puVar2 = param_3;
              }
            } while (uVar3 < 5);
            *(char *)(param_1 + 0x82) = *(char *)(param_1 + 0x82) + -1;
          }
          (*h1_gui->api_864)((uint)argument0);
          return uVar4;
        }
        uVar3 = uVar3 + 1 & 0xff;
      } while (uVar3 < 0x14);
    }
  }
  return uVar4;
}
