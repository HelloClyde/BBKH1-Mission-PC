#include "recovered.h"

/* WARNING: Type propagation algorithm not settling */

uint game_83c17d94(uint *param_1)

{
  byte bVar1;
  int iVar2;
  ushort uVar3;
  short sVar4;
  H1GuiApi_858 *pHVar5;
  uint uVar6;
  int iVar7;

  uVar6 = param_1[1];
  if (uVar6 == 1) {
    uVar6 = game_83c187a8();
    return uVar6;
  }
  if ((uVar6 == 0x1c) || (uVar6 == 0x39)) {
    game_83c19220();
  }
  else {
    uVar3 = (ushort)param_1[1];
    if (DAT_83cc1030 == uVar3) {
      game_83c23f10(-0x7c3399e0);
      return 0;
    }
    if (DAT_83cc1032 == uVar3) {
      game_83c080e4(-0x7c3399e0);
      return 0;
    }
    if (DAT_83cc1034 == uVar3) {
      game_83c42d24(-0x7c3399e0);
      return 0;
    }
    if (DAT_83cc1036 == uVar3) {
      if (DAT_83c793eb == '\0') {
        return 0;
      }
      if ((DAT_83cc66ca & 8) != 0) {
        return 0;
      }
      DAT_83cc66a0 = 1;
    }
    else if (DAT_83cc1038 == uVar3) {
      if (DAT_83c793eb == '\0') {
        return 0;
      }
      if ((DAT_83cc66ca & 4) != 0) {
        return 0;
      }
      if ((&DAT_83cc6826)[(uint)DAT_83cc66a1 * 0x24] != 0) {
        return 0;
      }
      DAT_83cc66a0 = 2;
      DAT_83cc66ad = DAT_83cc66a8 * '\t';
    }
    else {
      if (DAT_83cc103a == uVar3) {
        game_83c1560c();
        return 0;
      }
      if (DAT_83cc103c == uVar3) {
        game_83c142e8();
        return 0;
      }
      if (DAT_83cc103e == uVar3) {
        uVar6 = game_83c48e64(0x83cc6620,DAT_83c79490,'\x01');
        uVar3 = DAT_83c79490;
      }
      else {
        if (DAT_83cc1040 != uVar3) {
          if (DAT_83cc1042 == uVar3) {
            game_83c4963c();
            return 0;
          }
          if (DAT_83cc1044 == uVar3) {
            DAT_83c79404 = (uint)(DAT_83c79404 == 0);
            return 0;
          }
          sVar4 = DAT_83cc52f0;
          if ((((DAT_83cc1046 != uVar3) && (sVar4 = DAT_83cc52f2, DAT_83cc1048 != uVar3)) &&
              (sVar4 = DAT_83cc52f4, DAT_83cc104a != uVar3)) &&
             ((sVar4 = DAT_83cc52f6, DAT_83cc104c != uVar3 &&
              (sVar4 = DAT_83cc52f8, DAT_83cc104e != uVar3)))) {
            if (uVar6 == 0x68) {
              if (DAT_83cc66a2 == 0) {
                return 0;
              }
              bVar1 = DAT_83cc66a2;
              if (DAT_83cc66a1 != 0) {
                bVar1 = DAT_83cc66a1;
              }
              DAT_83cc66a1 = bVar1 - 1;
              return 0;
            }
            if (uVar6 != 0x6d) {
              return 0;
            }
            uVar6 = DAT_83cc66a2 - 1;
            if (DAT_83cc66a2 == 0) {
              return 0;
            }
            if ((int)(uint)DAT_83cc66a1 < (int)uVar6) {
              DAT_83cc66a1 = DAT_83cc66a1 + 1;
              return 0;
            }
            if (uVar6 != DAT_83cc66a1) {
              DAT_83cc66a1 = DAT_83cc66a2 - 1;
              return 0;
            }
            DAT_83cc66a1 = 0;
            return 0;
          }
          if ((DAT_83cc66ca & 4) != 0) {
            return 0;
          }
          uVar6 = game_83c2655c(sVar4,-0x7c3397dc,0x14);
          if (uVar6 == 0xffff) {
            return 0;
          }
          DAT_83cc66a1 = (byte)uVar6;
          uVar6 = (uint)DAT_83cc1038;
          pHVar5 = h1_gui->api_858;
          *param_1 = 0x10;
          param_1[1] = uVar6;
          (*pHVar5)(0x10,uVar6,param_1[2]);
          goto LAB_83c17f58;
        }
        uVar6 = game_83c48e64(0x83cc6620,DAT_83c79492,'\x01');
        uVar3 = DAT_83c79492;
      }
      if (uVar6 != 0) {
        game_83c3c4e0(uVar3,0,0,&DAT_83c793c6);
      }
    }
  }
LAB_83c17f58:
  uVar6 = 0;
  do {
    iVar7 = uVar6 * 0x48;
    iVar2 = uVar6 * 0x24;
    uVar6 = uVar6 + 1 & 0xff;
    if ((((&DAT_83cc6824)[iVar2] != 0) && ((&DAT_83cc682a)[iVar7] == '\x01')) &&
       ((byte)((&DAT_83cc6855)[iVar7] - 1) < 2)) {
      (&DAT_83cc682a)[iVar7] = 0;
    }
  } while (uVar6 < 0x14);
  return 0;
}
