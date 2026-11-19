#include "recovered.h"

longlong game_83c51bd0(uint param_1,uint param_2,uint param_3,uint param_4,int param_5)

{
  _Alignas(16) byte native_locals[48];
  uint uVar1;
  uint uVar2;
  uchar *puVar3;
  uint uVar4;
  uint extraout_v1;
  char *pcVar5;
  int iVar6;
  ulonglong uVar7;
  ulonglong uVar8;


  iVar6 = DAT_83c79380;
  switch(param_5) {
  case 1:
  case 0x65:
  case 0xc9:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7916c,DAT_83c79168);
    }
    else {
      (*(undefined8 *)(native_locals+0)) = game_83c68920(0x7fbfffff);
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_acos__DOMAIN_error_83c6cc98,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 2:
  case 0x66:
  case 0xca:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7916c,DAT_83c79168);
    }
    else {
      (*(undefined8 *)(native_locals+0)) = game_83c68920(0x7fbfffff);
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_asin__DOMAIN_error_83c6ccc4,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 3:
  case 0x67:
  case 0xcb:
    if (DAT_83c79380 != 0) {
      game_83c51114();
      return (ulonglong)extraout_v1 << 0x20;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7916c,DAT_83c79168);
    uVar2 = game_83c54590();
    if (uVar2 == 0) {
      if (DAT_83c79380 == 0) {
        game_83c66070(s_atan2__DOMAIN_error_83c6ccf0,DAT_83c794c8);
      }
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    break;
  case 4:
  case 0x68:
  case 0xcc:
    uVar2 = DAT_83c79170;
    uVar4 = DAT_83c79174;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79168;
      uVar4 = DAT_83c7916c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 5:
  case 0x69:
  case 0xcd:
    uVar2 = DAT_83c79170;
    uVar4 = DAT_83c79174;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79168;
      uVar4 = DAT_83c7916c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 6:
  case 0x6a:
  case 0xce:
    uVar2 = DAT_83c79170;
    uVar4 = DAT_83c79174;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79168;
      uVar4 = DAT_83c7916c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 7:
  case 0x6b:
  case 0xcf:
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 8:
  case 0x6c:
  case 0xd0:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_y0__DOMAIN_error_83c6cd58,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 9:
  case 0x6d:
  case 0xd1:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_y0__DOMAIN_error_83c6cd58,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 10:
  case 0x6e:
  case 0xd2:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_y1__DOMAIN_error_83c6cd78,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0xb:
  case 0x6f:
  case 0xd3:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_y1__DOMAIN_error_83c6cd78,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0xc:
  case 0x70:
  case 0xd4:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_yn__DOMAIN_error_83c6cd98,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0xd:
  case 0x71:
  case 0xd5:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_yn__DOMAIN_error_83c6cd98,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0xe:
  case 0x72:
  case 0xd6:
    uVar2 = DAT_83c79170;
    uVar4 = DAT_83c79174;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79168;
      uVar4 = DAT_83c7916c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0xf:
  case 0x73:
  case 0xd7:
    uVar2 = DAT_83c79170;
    uVar4 = DAT_83c79174;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79168;
      uVar4 = DAT_83c7916c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_lgamma__SING_error_83c6cdc4,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x10:
  case 0x74:
  case 0xd8:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_log__SING_error_83c6cdec,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x11:
  case 0x75:
  case 0xd9:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7917c,DAT_83c79178);
    }
    else {
      (*(undefined8 *)(native_locals+0)) = game_83c68920(0x7fbfffff);
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_log__DOMAIN_error_83c6ce00,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x12:
  case 0x76:
  case 0xda:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_log10__SING_error_83c6ce2c,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x13:
  case 0x77:
  case 0xdb:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7917c,DAT_83c79178);
    }
    else {
      (*(undefined8 *)(native_locals+0)) = game_83c68920(0x7fbfffff);
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_log10__DOMAIN_error_83c6ce40,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x14:
  case 0x78:
  case 0xdc:
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 0) {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        game_83c66070(s_pow_0_0___DOMAIN_error_83c6ce6c,DAT_83c794c8);
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    else {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7918c,DAT_83c79188);
    }
    break;
  case 0x15:
  case 0x79:
  case 0xdd:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7916c,DAT_83c79168);
      uVar7 = game_83c68dc0(param_3,param_4,DAT_83c79160,DAT_83c79164);
      uVar4 = (uint)(uVar7 >> 0x20);
      uVar2 = game_83c695c0(param_1,param_2,DAT_83c79590,DAT_83c79594);
      if ((int)uVar2 < 0) {
        uVar8 = game_83c62f30((uint)uVar7,uVar4);
        uVar1 = game_83c69410((uint)uVar8,(uint)(uVar8 >> 0x20),(uint)uVar7,uVar4);
        uVar2 = DAT_83c79178;
        uVar4 = DAT_83c7917c;
        iVar6 = DAT_83c79380;
joined_r0x83c52ec8:
        DAT_83c79380 = iVar6;
        if (uVar1 != 0) {
          (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
        }
      }
    }
    else {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79174,DAT_83c79170);
      uVar7 = game_83c68dc0(param_3,param_4,DAT_83c79160,DAT_83c79164);
      uVar4 = (uint)(uVar7 >> 0x20);
      uVar2 = game_83c695c0(param_1,param_2,DAT_83c79590,DAT_83c79594);
      if ((int)uVar2 < 0) {
        uVar8 = game_83c62f30((uint)uVar7,uVar4);
        uVar1 = game_83c69410((uint)uVar8,(uint)(uVar8 >> 0x20),(uint)uVar7,uVar4);
        uVar2 = DAT_83c79180;
        uVar4 = DAT_83c79184;
        iVar6 = DAT_83c79380;
        goto joined_r0x83c52ec8;
      }
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x16:
  case 0x7a:
  case 0xde:
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x17:
  case 0x7b:
  case 0xdf:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79590;
      uVar4 = DAT_83c79594;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_pow_0_neg___DOMAIN_error_83c6ce84,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x18:
  case 0x7c:
  case 0xe0:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    }
    else {
      (*(undefined8 *)(native_locals+0)) = game_83c69150(DAT_83c79590,DAT_83c79594,DAT_83c79590,DAT_83c79594);
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_neg__non_integral__DOMAIN_error_83c6cea0,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x19:
  case 0x7d:
  case 0xe1:
    if (DAT_83c79380 == 0) {
      uVar1 = game_83c694a0(param_1,param_2,DAT_83c79590,DAT_83c79594);
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
      if (0 < (int)uVar1) {
        uVar2 = DAT_83c79168;
        uVar4 = DAT_83c7916c;
      }
    }
    else {
      uVar1 = game_83c694a0(param_1,param_2,DAT_83c79590,DAT_83c79594);
      uVar2 = DAT_83c79180;
      uVar4 = DAT_83c79184;
      if (0 < (int)uVar1) {
        uVar2 = DAT_83c79170;
        uVar4 = DAT_83c79174;
      }
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x1a:
  case 0x7e:
  case 0xe2:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    }
    else {
      (*(undefined8 *)(native_locals+0)) = game_83c69150(DAT_83c79590,DAT_83c79594,DAT_83c79590,DAT_83c79594);
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_sqrt__DOMAIN_error_83c6cef4,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x1b:
  case 0x7f:
  case 0xe3:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(param_2,param_1);
    }
    else {
      (*(undefined8 *)(native_locals+0)) = game_83c69150(DAT_83c79590,DAT_83c79594,DAT_83c79590,DAT_83c79594);
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_fmod__DOMAIN_error_83c6cf20,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x1c:
  case 0x80:
  case 0xe4:
    (*(undefined8 *)(native_locals+0)) = game_83c69150(DAT_83c79590,DAT_83c79594,DAT_83c79590,DAT_83c79594);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_remainder__DOMAIN_error_83c6cf5c,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x1d:
  case 0x81:
  case 0xe5:
    (*(undefined8 *)(native_locals+0)) = game_83c69150(DAT_83c79590,DAT_83c79594,DAT_83c79590,DAT_83c79594);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_acosh__DOMAIN_error_83c6cf90,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x1e:
  case 0x82:
  case 0xe6:
    (*(undefined8 *)(native_locals+0)) = game_83c69150(DAT_83c79590,DAT_83c79594,DAT_83c79590,DAT_83c79594);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_atanh__DOMAIN_error_83c6cfc0,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x1f:
  case 0x83:
  case 0xe7:
    (*(undefined8 *)(native_locals+0)) = game_83c69150(param_1,param_2,DAT_83c79590,DAT_83c79594);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_atanh__SING_error_83c6cfd8,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x20:
  case 0x84:
  case 0xe8:
    uVar1 = game_83c694a0(param_1,param_2,DAT_83c79590,DAT_83c79594);
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (0 < (int)uVar1) {
      uVar2 = DAT_83c79170;
      uVar4 = DAT_83c79174;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x21:
  case 0x85:
  case 0xe9:
    (*(undefined8 *)(native_locals+0)) = game_83c63150(DAT_83c79590,DAT_83c79594,param_1,param_2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x22:
  case 0x86:
  case 0xea:
    pcVar5 = &DAT_83c6d004;
    if ((99 < param_5) && (pcVar5 = &DAT_83c6d008, 199 < param_5)) {
      pcVar5 = &DAT_83c6d00c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(pcVar5,DAT_83c794c8);
          game_83c66070(s___TLOSS_error_83c6d010,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x23:
  case 0x87:
  case 0xeb:
    pcVar5 = &DAT_83c6cd4c;
    if ((99 < param_5) && (pcVar5 = &DAT_83c6cd50, 199 < param_5)) {
      pcVar5 = &DAT_83c6cd54;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(pcVar5,DAT_83c794c8);
          game_83c66070(s___TLOSS_error_83c6d010,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x24:
  case 0x88:
  case 0xec:
    pcVar5 = &DAT_83c6d020;
    if ((99 < param_5) && (pcVar5 = &DAT_83c6d024, 199 < param_5)) {
      pcVar5 = &DAT_83c6d028;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(pcVar5,DAT_83c794c8);
          game_83c66070(s___TLOSS_error_83c6d010,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x25:
  case 0x89:
  case 0xed:
    pcVar5 = &DAT_83c6cd6c;
    if ((99 < param_5) && (pcVar5 = &DAT_83c6cd70, 199 < param_5)) {
      pcVar5 = &DAT_83c6cd74;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(pcVar5,DAT_83c794c8);
          game_83c66070(s___TLOSS_error_83c6d010,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x26:
  case 0x8a:
  case 0xee:
    pcVar5 = &DAT_83c6d02c;
    if ((99 < param_5) && (pcVar5 = &DAT_83c6d030, 199 < param_5)) {
      pcVar5 = &DAT_83c6d034;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(pcVar5,DAT_83c794c8);
          game_83c66070(s___TLOSS_error_83c6d010,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x27:
  case 0x8b:
  case 0xef:
    pcVar5 = &DAT_83c6cd8c;
    if ((99 < param_5) && (pcVar5 = &DAT_83c6cd90, 199 < param_5)) {
      pcVar5 = &DAT_83c6cd94;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(pcVar5,DAT_83c794c8);
          game_83c66070(s___TLOSS_error_83c6d010,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x28:
  case 0x8c:
  case 0xf0:
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79174,DAT_83c79170);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x29:
  case 0x8d:
  case 0xf1:
    (*(undefined8 *)(native_locals+0)) = game_83c68920(0x7fbfffff);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_tgamma__SING_error_83c6d050,DAT_83c794c8);
          (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79174,DAT_83c79170);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x2a:
  case 0x8e:
  case 0xf2:
    (*(undefined8 *)(native_locals+0)) = CONCAT44(param_2,param_1);
    if ((DAT_83c79380 == -1) || (DAT_83c79380 == 2)) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7918c,DAT_83c79188);
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x2b:
  case 0x8f:
  case 0xf3:
    uVar2 = DAT_83c79170;
    uVar4 = DAT_83c79174;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79590;
      uVar4 = DAT_83c79594;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        if (DAT_83c79380 == 0) {
          game_83c66070(s_pow_0_neg___DOMAIN_error_83c6ce84,DAT_83c794c8);
        }
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x2c:
  case 0x90:
  case 0xf4:
    uVar2 = DAT_83c79170;
    uVar4 = DAT_83c79174;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79168;
      uVar4 = DAT_83c7916c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x2d:
  case 0x91:
  case 0xf5:
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x2e:
  case 0x92:
  case 0xf6:
    uVar2 = DAT_83c79170;
    uVar4 = DAT_83c79174;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79168;
      uVar4 = DAT_83c7916c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x2f:
  case 0x93:
  case 0xf7:
    (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c79594,DAT_83c79590);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '\"';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x30:
  case 0x94:
  case 0xf8:
    uVar2 = DAT_83c79180;
    uVar4 = DAT_83c79184;
    if (DAT_83c79380 == 0) {
      uVar2 = DAT_83c79178;
      uVar4 = DAT_83c7917c;
    }
    (*(undefined8 *)(native_locals+0)) = CONCAT44(uVar4,uVar2);
    if (DAT_83c79380 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '\"';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
    break;
  case 0x31:
  case 0x95:
  case 0xf9:
    if (DAT_83c79380 == 0) {
      (*(undefined8 *)(native_locals+0)) = CONCAT44(DAT_83c7917c,DAT_83c79178);
    }
    else {
      (*(undefined8 *)(native_locals+0)) = game_83c68920(0x7fbfffff);
    }
    if (iVar6 == 2) {
      puVar3 = game_83c51108();
      puVar3[0] = '!';
      puVar3[1] = '\0';
      puVar3[2] = '\0';
      puVar3[3] = '\0';
    }
    else {
      uVar2 = game_83c54590();
      if (uVar2 == 0) {
        puVar3 = game_83c51108();
        puVar3[0] = '!';
        puVar3[1] = '\0';
        puVar3[2] = '\0';
        puVar3[3] = '\0';
      }
    }
  }
  return (*(undefined8 *)(native_locals+0));
}
