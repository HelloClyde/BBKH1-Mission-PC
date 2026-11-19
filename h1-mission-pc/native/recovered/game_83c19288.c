#include "recovered.h"

uint game_83c19288(int param_1)

{
  _Alignas(16) byte native_locals[184];
  bool bVar1;
  byte bVar2;
  uint argument1;
  undefined3 extraout_var;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  H1GuiApi_858 *pHVar7;
  int iVar8;
  uint uVar9;
  char *pcVar10;
  uint uVar11;
  uint uVar12;
  uchar *puVar13;















  argument1 = (*h1_gui->api_898)();
  uVar11 = 0;
  if (argument1 != 0) {
    (*h1_gui->api_900)(0x15f9fc,argument1);
    (*h1_gui->api_8fc)(0,argument1);
    (*h1_gui->api_908)(5,argument1);
    DAT_83c79438 = game_83c19fd0();
    if (CONCAT31(extraout_var,DAT_83c79438) == 0) {
      DAT_83c793ea = 9;
      game_83c13910(0x83c6a798,100,0);
      uVar11 = 0;
    }
    else {
      game_83c37b40(99,'\x01',2);
      (*(uint *)(native_locals+96)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',3);
      uVar12 = (uint)DAT_83c793a8;
      puVar13 = (uchar *)(param_1 + 0x28);
      game_83c3c1cc(0x2713,(*(int (*)[8])(native_locals+32)));
      game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+64)));
      game_83c51088((char *)puVar13,s_EEBBK_G_Team_83c6a7a8);
      game_83c510ac((*(uchar (*)[12])(native_locals+16)),'\0',0xd);
      game_83c510d4((*(uchar (*)[12])(native_locals+16)),puVar13,0xc);
      (*(undefined1 *)(native_locals+28)) = 0;
      uVar3 = game_83c50d94((char *)puVar13);
      (*(int *)(native_locals+0)) = 0x144;
      bVar1 = true;
      uVar3 = uVar3 & 0xff;
      uVar11 = 1;
      (*h1_gui->api_858)(0x144,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
      (*(int *)(native_locals+108)) = 1;
      (*(int *)(native_locals+112)) = 0;
      (*(int *)(native_locals+116)) = 0;
      (*(uint *)(native_locals+100)) = 0;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 0x10) {
          uVar4 = uVar11;
          if ((*(uint *)(native_locals+4)) == 0x69) {
            if (uVar11 == 1) {
LAB_83c19f24:
              *(byte *)(param_1 + 0x34) = *(char *)(param_1 + 0x34) + 1U & 1;
            }
            else if (uVar11 == 2) {
              bVar2 = *(char *)(param_1 + 0x36) + 3;
LAB_83c19f18:
              *(byte *)(param_1 + 0x36) = bVar2 & 3;
            }
LAB_83c19e30:
            (*(int *)(native_locals+108)) = 1;
            audio_play_sample(5,(*(int (*)[8])(native_locals+64)),1,1);
          }
          else {
            if ((int)(*(uint *)(native_locals+4)) < 0x6a) {
              if ((*(uint *)(native_locals+4)) == 0x1c) {
                if (uVar11 == 0) {
                  if (*(char *)(param_1 + 0x28) != '\0') {
LAB_83c19e5c:
                    (*(uint *)(native_locals+104)) = 1;
                    bVar1 = false;
                    (*(int *)(native_locals+108)) = 1;
                    goto LAB_83c19da4;
                  }
                  game_83c13910(0x83c6a7b8,100,0);
                }
                else {
                  if (*(char *)(param_1 + 0x28) != '\0') goto LAB_83c19e5c;
                  game_83c13910(0x83c6a7b8,100,0);
                  uVar11 = 0;
                }
                (*h1_gui->api_ad8)(0);
                goto LAB_83c194b4;
              }
              if ((*(uint *)(native_locals+4)) != 0x67) goto LAB_83c19da4;
              uVar4 = uVar11 + 2;
LAB_83c19df8:
              uVar4 = uVar4 % 3;
              goto LAB_83c19e30;
            }
            if ((*(uint *)(native_locals+4)) == 0x6c) {
              uVar4 = uVar11 + 1;
              goto LAB_83c19df8;
            }
            if ((int)(*(uint *)(native_locals+4)) < 0x6d) {
              if ((*(uint *)(native_locals+4)) == 0x6a) {
                if (uVar11 == 1) goto LAB_83c19f24;
                if (uVar11 == 2) {
                  bVar2 = *(char *)(param_1 + 0x36) + 1;
                  goto LAB_83c19f18;
                }
                goto LAB_83c19e30;
              }
            }
            else if ((*(uint *)(native_locals+4)) == 0x6f) {
              if ((uVar11 != 0) || (*(char *)(param_1 + 0x28) == '\0')) goto LAB_83c194b4;
              uVar9 = game_83c16224((char *)puVar13);
              if (uVar9 == 1) {
                uVar9 = uVar3 - 1;
                *(undefined1 *)(uVar3 + param_1 + 0x27) = 0;
              }
              else {
                if (uVar9 != 2) goto LAB_83c194b4;
                uVar9 = uVar3 - 2;
                *(undefined1 *)(uVar3 + param_1 + 0x26) = 0;
                *(undefined1 *)(uVar3 + param_1 + 0x27) = 0;
              }
              uVar3 = uVar9 & 0xff;
              (*(int *)(native_locals+108)) = 1;
            }
          }
LAB_83c19da4:
          if (uVar11 == 0) {
            uVar11 = uVar4;
            if (uVar4 != 0) {
              (*h1_gui->api_adc)();
            }
          }
          else {
            uVar11 = uVar4;
            if (uVar4 == 0) {
              (*h1_gui->api_ad8)(0);
            }
          }
LAB_83c1949c:
          game_83c15d58(&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+108)) == 1) {
            resource_draw((*(uint *)(native_locals+96)),0,0,0x1e0,0x110,0,0,argument1,0);
            game_83c510d4((*(uchar (*)[12])(native_locals+16)),puVar13,0xc);
            (*(undefined1 *)(native_locals+28)) = 0;
            (*(int *)(native_locals+108)) = 0;
            (*h1_gui->api_914)((int)(short)DAT_83c6a9b8,(int)(short)DAT_83c6a9ba,(uint)(*(uchar (*)[12])(native_locals+16)),
                               argument1,1);
            if ((uVar11 == 0) && ((*(uint *)(native_locals+100)) == 0xf)) {
              iVar5 = game_83c50d94((char *)(*(uchar (*)[12])(native_locals+16)));
              uVar4 = (uint)DAT_83c6a9b8;
              iVar6 = game_83c50d94((char *)(*(uchar (*)[12])(native_locals+16)));
              (*h1_gui->api_8c0)((int)((uVar4 + iVar5 * 8) * 0x10000) >> 0x10,
                                 (int)((DAT_83c6a9ba - 2) * 0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6a9b8 + iVar6 * 8 + 1) * 0x10000) >> 0x10,
                                 (int)((DAT_83c6a9ba + 0xe) * 0x10000) >> 0x10,argument1);
              bVar2 = *(byte *)(param_1 + 0x34);
            }
            else {
              bVar2 = *(byte *)(param_1 + 0x34);
            }
            uVar4 = (uint)bVar2;
            resource_draw(uVar12,(&DAT_83c6a9bc)[uVar4 * 4],(&DAT_83c6a9be)[uVar4 * 4],
                         (&DAT_83c6a9c0)[uVar4 * 4],(&DAT_83c6a9c2)[uVar4 * 4],
                         *(short *)(&DAT_83c6aa04 + uVar4 * 4),*(short *)(&DAT_83c6aa06 + uVar4 * 4)
                         ,argument1,0);
            uVar4 = (uint)*(byte *)(param_1 + 0x36);
            resource_draw(uVar12,(&DAT_83c6a9cc)[uVar4 * 4],(&DAT_83c6a9ce)[uVar4 * 4],
                         (&DAT_83c6a9d0)[uVar4 * 4],(&DAT_83c6a9d2)[uVar4 * 4],
                         *(short *)(&DAT_83c6aa0c + uVar4 * 4),*(short *)(&DAT_83c6aa0e + uVar4 * 4)
                         ,argument1,0);
            if (*(char *)(param_1 + 0x34) != '\0') {
              resource_draw(uVar12,DAT_83c6a9fc,DAT_83c6a9fe,DAT_83c6aa00,DAT_83c6aa02,DAT_83c6aa2c,
                           DAT_83c6aa2e,argument1,0);
            }
            if ((*(int *)(native_locals+112)) != 0) {
              resource_draw(uVar12,DAT_83c6a9f4,DAT_83c6a9f6,DAT_83c6a9f8,DAT_83c6a9fa,DAT_83c6aa24,
                           DAT_83c6aa26,argument1,0);
            }
            if ((*(int *)(native_locals+116)) != 0) {
              resource_draw(uVar12,DAT_83c6a9ec,DAT_83c6a9ee,DAT_83c6a9f0,DAT_83c6a9f2,DAT_83c6aa1c,
                           DAT_83c6aa1e,argument1,0);
            }
            (*h1_gui->api_8a0)(0,argument1);
          }
        }
        else {
          if (0x10 < (*(int *)(native_locals+0))) {
            if ((*(int *)(native_locals+0)) == 0x12) {
              if ((*(uint *)(native_locals+4)) == 1) {
                bVar1 = false;
                (*(uint *)(native_locals+104)) = 0;
              }
            }
            else if ((*(int *)(native_locals+0)) < 0x12) {
              if (uVar11 != 0) goto LAB_83c194b4;
              uVar3 = game_83c50d94((char *)puVar13);
              uVar3 = uVar3 & 0xff;
              if (uVar3 < 0xc) {
                if ((int)(*(uint *)(native_locals+4)) < 0x80) {
                  if ((((*(uint *)(native_locals+4)) - 0x30 < 10) || ((*(uint *)(native_locals+4)) - 0x41 < 0x1a)) ||
                     ((*(uint *)(native_locals+4)) - 0x61 < 0x1a)) {
                    iVar5 = uVar3 + param_1;
                    uVar3 = uVar3 + 1 & 0xff;
                    (*(int *)(native_locals+108)) = 1;
                    (*(int *)(native_locals+120)) = 0;
                    *(undefined1 *)(iVar5 + 0x28) = (undefined1)(*(uint *)(native_locals+4));
                  }
                }
                else {
                  if (((*(int *)(native_locals+120)) == 0) && (10 < uVar3)) goto LAB_83c194b4;
                  *(undefined1 *)(uVar3 + param_1 + 0x28) = (undefined1)(*(uint *)(native_locals+4));
                  uVar3 = uVar3 + 1 & 0xff;
                  (*(int *)(native_locals+108)) = 1;
                  if ((*(int *)(native_locals+120)) == 0) {
                    (*(int *)(native_locals+120)) = 1;
                  }
                  else if ((*(int *)(native_locals+120)) == 1) {
                    (*(int *)(native_locals+120)) = 0;
                  }
                }
              }
            }
            else if ((*(int *)(native_locals+0)) == 0x144) {
              (*(uint *)(native_locals+100)) = (*(uint *)(native_locals+100)) + 1 & 0xff;
              if ((*(uint *)(native_locals+100)) != 0xf) {
                if ((*(uint *)(native_locals+100)) != 0x1e) goto LAB_83c1949c;
                (*(uint *)(native_locals+100)) = 0;
              }
LAB_83c19938:
              (*(int *)(native_locals+108)) = 1;
            }
            goto LAB_83c1949c;
          }
          if ((*(int *)(native_locals+0)) == 1) {
            iVar5 = (int)(short)(*(undefined4 *)(native_locals+8));
            iVar6 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
            if ((((short)DAT_83c6a9b8 + -10 < iVar5) && (iVar5 < (short)DAT_83c6a9b8 + 0x87)) &&
               (((short)DAT_83c6a9ba + -8 < iVar6 && (iVar6 < (short)DAT_83c6a9ba + 0x14)))) {
              uVar4 = 0;
              audio_play_sample(5,(*(int (*)[8])(native_locals+64)),1,1);
              goto LAB_83c19aa4;
            }
            if ((((iVar5 - 0x34U & 0xffff) < 0x6c) && (0x7f < iVar6)) && (iVar6 < 0x99)) {
              uVar4 = 0;
              iVar8 = 0;
              do {
                if (((*(short *)((int)&DAT_83c6a9bc + iVar8) < iVar5) &&
                    (iVar5 < (int)*(short *)((int)&DAT_83c6a9bc + iVar8) +
                             (int)*(short *)((int)&DAT_83c6a9c0 + iVar8))) &&
                   ((*(short *)((int)&DAT_83c6a9be + iVar8) < iVar6 &&
                    (iVar6 < (int)*(short *)((int)&DAT_83c6a9be + iVar8) +
                             (int)*(short *)((int)&DAT_83c6a9c2 + iVar8))))) {
                  if (uVar4 < 2) {
                    audio_play_sample(5,(*(int (*)[8])(native_locals+64)),1,1);
                    *(char *)(param_1 + 0x34) = (char)uVar4;
                    uVar4 = 1;
                    goto LAB_83c19aa4;
                  }
                  break;
                }
                uVar4 = uVar4 + 1 & 0xffff;
                iVar8 = uVar4 << 3;
              } while (uVar4 < 2);
            }
            else {
              if (((0xe7 < (iVar5 - 0x34U & 0xffff)) || (iVar6 < 0xb8)) || (0xd0 < iVar6)) {
                uVar4 = uVar11;
                if (((iVar5 - 0x143U < 0x5c) && (0xe8 < iVar6)) && (iVar6 < 0x102)) {
                  audio_play_sample(4,(*(int (*)[8])(native_locals+32)),1,1);
                  (*(int *)(native_locals+112)) = 1;
                }
                else {
                  if (((0x5b < iVar5 - 0x41U) || (iVar6 < 0xe9)) || (0x101 < iVar6))
                  goto LAB_83c194b4;
                  audio_play_sample(4,(*(int (*)[8])(native_locals+32)),1,1);
                  (*(int *)(native_locals+116)) = 1;
                }
LAB_83c19aa4:
                if (uVar11 == 0) {
                  uVar11 = uVar4;
                  if (uVar4 != 0) {
                    (*h1_gui->api_adc)();
                  }
                }
                else {
                  uVar11 = uVar4;
                  if (uVar4 == 0) {
                    (*h1_gui->api_ad8)(0);
                  }
                }
                goto LAB_83c19938;
              }
              uVar4 = 0;
              iVar8 = 0;
              do {
                if ((((*(short *)((int)&DAT_83c6a9cc + iVar8) < iVar5) &&
                     (iVar5 < (int)*(short *)((int)&DAT_83c6a9cc + iVar8) +
                              (int)*(short *)((int)&DAT_83c6a9d0 + iVar8))) &&
                    (*(short *)((int)&DAT_83c6a9ce + iVar8) < iVar6)) &&
                   (iVar6 < (int)*(short *)((int)&DAT_83c6a9ce + iVar8) +
                            (int)*(short *)((int)&DAT_83c6a9d2 + iVar8))) {
                  if (uVar4 < 4) {
                    audio_play_sample(5,(*(int (*)[8])(native_locals+64)),1,1);
                    *(char *)(param_1 + 0x36) = (char)uVar4;
                    uVar4 = 2;
                    goto LAB_83c19aa4;
                  }
                  break;
                }
                uVar4 = uVar4 + 1 & 0xffff;
                iVar8 = uVar4 << 3;
              } while (uVar4 < 4);
            }
          }
          else {
            if ((*(int *)(native_locals+0)) != 2) goto LAB_83c1949c;
            iVar5 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
            if ((((int)(short)(*(undefined4 *)(native_locals+8)) - 0x143U < 0x5c) && (0xe8 < iVar5)) && (iVar5 < 0x102)) {
              (*(uint *)(native_locals+4)) = 0x1c;
              pHVar7 = h1_gui->api_858;
              uVar4 = 0x10;
              uVar9 = 0x1c;
              (*(int *)(native_locals+0)) = 0x10;
            }
            else {
              if (((0x5b < (int)(short)(*(undefined4 *)(native_locals+8)) - 0x41U) || (iVar5 < 0xe9)) || (0x101 < iVar5)) {
                (*(int *)(native_locals+112)) = 0;
                (*(int *)(native_locals+116)) = 0;
                goto LAB_83c19938;
              }
              uVar4 = 0x12;
              pHVar7 = h1_gui->api_858;
              (*(int *)(native_locals+0)) = 0x12;
              (*(uint *)(native_locals+4)) = 1;
              uVar9 = 1;
            }
            (*pHVar7)(uVar4,uVar9,(*(undefined4 *)(native_locals+8)));
          }
        }
LAB_83c194b4:
      } while (bVar1);
      pcVar10 = &DAT_83cc1080 + (*(uint *)(native_locals+96));
      (*h1_gui->api_adc)();
      (*h1_gui->api_908)(0,argument1);
      (*h1_gui->api_89c)(argument1);
      if (*pcVar10 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+96)) * 0xc));
        *pcVar10 = '\0';
      }
      if ((&DAT_83cc1080)[uVar12] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar12 * 0xc));
        (&DAT_83cc1080)[uVar12] = '\0';
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+32)));
      resource_release(0x2713);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+64)));
      resource_release(0x2714);
      uVar11 = (*(uint *)(native_locals+104));
    }
  }
  return uVar11;
}
