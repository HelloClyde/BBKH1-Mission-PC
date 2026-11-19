#include "recovered.h"

uint game_83c369f0(void)

{
  _Alignas(16) byte native_locals[176];
  bool bVar1;
  uint argument1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  char *pcVar9;
  int iVar10;
  uint uVar11;
  ushort *puVar12;
  uint uVar13;
  uint uVar14;
















  argument1 = (*h1_gui->api_898)();
  uVar2 = 0;
  if (argument1 != 0) {
    (*h1_gui->api_900)(0,argument1);
    (*h1_gui->api_908)(0,argument1);
    uVar2 = (*h1_gui->api_898)();
    if (uVar2 == 0) {
      uVar2 = (*h1_gui->api_89c)(argument1);
    }
    else {
      (*h1_gui->api_900)(0,uVar2);
      (*(int *)(native_locals+100)) = 1;
      (*(uint *)(native_locals+92)) = 0;
      (*h1_gui->api_908)(0,uVar2);
      (*(int *)(native_locals+104)) = 1;
      (*h1_gui->api_8a0)(argument1,0);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+48)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
      game_83c37b40(99,'\x01',0x2c);
      (*(uint *)(native_locals+80)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x2d);
      (*(uint *)(native_locals+84)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+88)) = (uint)DAT_83c793a8;
      resource_draw_blended((*(uint *)(native_locals+88)),0,0,0x1e0,0x110,0,0,argument1,0,0x28);
      (*(int *)(native_locals+112)) = (uint)DAT_83c6aefc << 0x10;
      (*(int *)(native_locals+108)) = (*(int *)(native_locals+112)) >> 0x10;
      (*(int *)(native_locals+116)) = (uint)DAT_83c6aefe << 0x10;
      uVar13 = (int)(DAT_83c793c4 - 1) / 0x28;
      uVar14 = uVar13 & 0xff;
      (*(uint *)(native_locals+96)) = (uVar13 & 0x7f) << 1;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        uVar13 = (*(uint *)(native_locals+96));
        iVar10 = (*(int *)(native_locals+116)) >> 0x10;
        if ((*(int *)(native_locals+0)) == 2) {
          iVar5 = (int)(short)(*(undefined4 *)(native_locals+8));
          (*(int *)(native_locals+104)) = 1;
          iVar4 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
          if ((((short)DAT_83c6aedc + 0xd2 < iVar5) && (iVar5 < (short)DAT_83c6aedc + 0xe6)) &&
             (((short)DAT_83c6aede + 5 < iVar4 && (iVar4 < (short)DAT_83c6aede + 0x19)))) {
            (*(int *)(native_locals+0)) = 0x10;
            (*(int *)(native_locals+4)) = 1;
            (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
            goto LAB_83c36c90;
          }
          iVar8 = (int)(short)DAT_83c6aedc;
          if ((((iVar8 + 0x12 < iVar5) && (iVar5 < iVar8 + 0x69)) &&
              (iVar7 = (int)(short)DAT_83c6aede, iVar7 + 0x20 < iVar4)) && (iVar4 < iVar7 + 200)) {
            uVar3 = 0;
            do {
              if (((iVar8 + (short)DAT_83c6aee4 < iVar5) &&
                  (iVar5 < iVar8 + (short)DAT_83c6aee4 + (*(int *)(native_locals+108)))) &&
                 ((iVar7 + (short)(&DAT_83c6aee8)[uVar3] < iVar4 &&
                  ((iVar4 < iVar7 + (short)(&DAT_83c6aee8)[uVar3] + iVar10 &&
                   ((&DAT_83cdc603)[((uVar14 & 0x7f) * 0x14 + uVar3) * 0x14] != '\0')))))) {
                (*(int *)(native_locals+100)) = 0;
                (*(uint *)(native_locals+96)) = (uVar14 & 0x7f) * 2;
              }
              uVar3 = uVar3 + 1 & 0xff;
              uVar13 = (*(uint *)(native_locals+96));
            } while (uVar3 < 10);
          }
          else {
            iVar8 = (int)(short)DAT_83c6aedc;
            if ((iVar8 + 0x86 < iVar5) && (iVar5 < iVar8 + 0xdc)) {
              iVar7 = (int)(short)DAT_83c6aede;
              if ((iVar7 + 0x1e < iVar4) && (iVar4 < iVar7 + 200)) {
                uVar3 = 0;
                do {
                  if ((((iVar8 + (short)DAT_83c6aee6 < iVar5) &&
                       (iVar5 < iVar8 + (short)DAT_83c6aee6 + (*(int *)(native_locals+108)))) &&
                      (iVar7 + (short)(&DAT_83c6aee8)[uVar3] < iVar4)) &&
                     ((iVar4 < iVar7 + (short)(&DAT_83c6aee8)[uVar3] + iVar10 &&
                      (uVar13 = uVar14 * 2 + 1 & 0xff,
                      (&DAT_83cdc603)[(uVar13 * 10 + uVar3) * 0x14] != '\0')))) {
                    (*(int *)(native_locals+100)) = 0;
                    (*(uint *)(native_locals+96)) = uVar13;
                  }
                  uVar3 = uVar3 + 1 & 0xff;
                  uVar13 = (*(uint *)(native_locals+96));
                } while (uVar3 < 10);
              }
            }
          }
LAB_83c36c74:
          (*(uint *)(native_locals+96)) = uVar13;
          game_83c15d58(&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+104)) == 1) {
            (*(int *)(native_locals+104)) = 0;
            (*h1_gui->api_8a0)(uVar2,argument1);
            uVar13 = (*(uint *)(native_locals+84));
            if (uVar14 == 0) {
              uVar13 = (*(uint *)(native_locals+80));
            }
            resource_draw(uVar13,DAT_83c6aedc,DAT_83c6aede,DAT_83c6aee0,DAT_83c6aee2,0,0,uVar2,1);
            uVar13 = 0;
            iVar5 = (*(int *)(native_locals+112)) >> 0x10;
            iVar10 = uVar14 * 0x14;
            do {
              if ((&DAT_83cdc5f6)[iVar10 * 0x14] != '\0') {
                uVar11 = (uint)DAT_83c6aedc;
                uVar3 = (uint)DAT_83c6aee4;
                iVar4 = game_83c50d94(&DAT_83cdc5f6 + iVar10 * 0x14);
                (*h1_gui->api_914)((int)((uVar11 + uVar3 + ((uint)(iVar5 + iVar4 * -6) >> 1)) *
                                        0x10000) >> 0x10,
                                   (int)(((uint)DAT_83c6aede + (uint)(ushort)(&DAT_83c6aee8)[uVar13]
                                         + 2) * 0x10000) >> 0x10,
                                   (uint)(&DAT_83cdc5f6 + iVar10 * 0x14),uVar2,1);
              }
              uVar13 = uVar13 + 1 & 0xff;
              iVar10 = uVar14 * 0x14 + uVar13;
            } while (uVar13 < 10);
            uVar13 = 0;
            iVar5 = (*(int *)(native_locals+112)) >> 0x10;
            iVar10 = uVar14 * 0x14;
            do {
              if ((&DAT_83cdc6be)[iVar10 * 0x14] != '\0') {
                uVar11 = (uint)DAT_83c6aedc;
                uVar3 = (uint)DAT_83c6aee6;
                iVar4 = game_83c50d94(&DAT_83cdc6be + iVar10 * 0x14);
                (*h1_gui->api_914)((int)((uVar11 + uVar3 + ((uint)(iVar5 + iVar4 * -6) >> 1)) *
                                        0x10000) >> 0x10,
                                   (int)(((uint)DAT_83c6aede + (uint)(ushort)(&DAT_83c6aee8)[uVar13]
                                         + 2) * 0x10000) >> 0x10,
                                   (uint)(&DAT_83cdc6be + iVar10 * 0x14),uVar2,1);
              }
              uVar13 = uVar13 + 1 & 0xff;
              iVar10 = uVar14 * 0x14 + uVar13;
            } while (uVar13 < 10);
            if (((*(uint *)(native_locals+92)) != 0xff) &&
               ((&DAT_83cdc5f6)[((*(uint *)(native_locals+96)) * 10 + (*(uint *)(native_locals+92))) * 0x14] != '\0')) {
              (*h1_gui->api_8c0)((int)(((uint)DAT_83c6aedc + (uint)(&DAT_83c6aee4)[(*(uint *)(native_locals+96)) & 1]) *
                                      0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6aede +
                                       (uint)(ushort)(&DAT_83c6aee8)[(*(uint *)(native_locals+92))]) * 0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6aefc +
                                        (uint)DAT_83c6aedc + (uint)(&DAT_83c6aee4)[(*(uint *)(native_locals+96)) & 1] +
                                       -1) * 0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6aefe +
                                        (uint)DAT_83c6aede +
                                        (uint)(ushort)(&DAT_83c6aee8)[(*(uint *)(native_locals+92))] + -1) * 0x10000) >>
                                 0x10,uVar2);
            }
            (*h1_gui->api_8a0)(0,uVar2);
          }
        }
        else {
          if ((*(int *)(native_locals+0)) < 3) {
            iVar5 = (int)(short)(*(undefined4 *)(native_locals+8));
            if ((*(int *)(native_locals+0)) == 1) {
              iVar4 = (int)(short)DAT_83c6aedc;
              iVar8 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
              if ((((iVar4 + 0x12 < iVar5) && (iVar5 < iVar4 + 0x69)) &&
                  (iVar7 = (int)(short)DAT_83c6aede, iVar7 + 0x20 < iVar8)) && (iVar8 < iVar7 + 200)
                 ) {
                uVar3 = 0;
                do {
                  if (((iVar4 + (short)DAT_83c6aee4 < iVar5) &&
                      (iVar5 < iVar4 + (short)DAT_83c6aee4 + (*(int *)(native_locals+108)))) &&
                     ((iVar7 + (short)(&DAT_83c6aee8)[uVar3] < iVar8 &&
                      (iVar8 < iVar7 + (short)(&DAT_83c6aee8)[uVar3] + iVar10)))) {
                    (*(uint *)(native_locals+96)) = (uVar14 & 0x7f) * 2;
                    iVar10 = (uVar14 & 0x7f) * 10;
                    goto LAB_83c372e0;
                  }
                  uVar3 = uVar3 + 1 & 0xff;
                } while (uVar3 < 10);
              }
              else {
                iVar4 = (int)(short)DAT_83c6aedc;
                if ((iVar4 + 0x86 < iVar5) && (iVar5 < iVar4 + 0xdc)) {
                  iVar7 = (int)(short)DAT_83c6aede;
                  if ((iVar7 + 0x1e < iVar8) && (iVar8 < iVar7 + 200)) {
                    uVar3 = 0;
LAB_83c37394:
                    if ((((iVar5 <= iVar4 + (short)DAT_83c6aee6) ||
                         (iVar4 + (short)DAT_83c6aee6 + (*(int *)(native_locals+108)) <= iVar5)) ||
                        (iVar8 <= iVar7 + (short)(&DAT_83c6aee8)[uVar3])) ||
                       (iVar7 + (short)(&DAT_83c6aee8)[uVar3] + iVar10 <= iVar8)) goto LAB_83c373cc;
                    (*(uint *)(native_locals+96)) = uVar14 * 2 + 1 & 0xff;
                    iVar10 = (*(uint *)(native_locals+96)) * 5;
LAB_83c372e0:
                    if ((&DAT_83cdc603)[(iVar10 * 2 + uVar3) * 0x14] != '\0') {
                      (*(int *)(native_locals+104)) = 1;
                      (*(uint *)(native_locals+92)) = uVar3;
                      uVar13 = (*(uint *)(native_locals+96));
                    }
                    goto LAB_83c36c74;
                  }
                }
                if ((((short)DAT_83c6aedc + 0xb9 < iVar5) && (iVar5 < (short)DAT_83c6aedc + 0xe1))
                   && (((short)DAT_83c6aede + 0xcb < iVar8 && (iVar8 < (short)DAT_83c6aede + 0xd8)))
                   ) {
                  if (uVar14 == 0) {
                    uVar14 = 1;
                    uVar3 = 5;
                    piVar6 = (*(int (*)[8])(native_locals+48));
                    (*(uint *)(native_locals+96)) = 2;
                    (*(uint *)(native_locals+92)) = 0;
LAB_83c3746c:
                    (*(int *)(native_locals+104)) = 1;
                    audio_play_sample(uVar3,piVar6,1,1);
                    uVar13 = (*(uint *)(native_locals+96));
                  }
                }
                else if ((((short)DAT_83c6aedc + 0xf < iVar5) &&
                         (iVar5 < (short)DAT_83c6aedc + 0x37)) &&
                        (((short)DAT_83c6aede + 0xcb < iVar8 &&
                         ((iVar8 < (short)DAT_83c6aede + 0xd8 && (uVar3 = 5, uVar14 == 1)))))) {
                  piVar6 = (*(int (*)[8])(native_locals+48));
                  uVar14 = 0;
                  (*(uint *)(native_locals+96)) = 0;
                  (*(uint *)(native_locals+92)) = 0;
                  goto LAB_83c3746c;
                }
              }
            }
            goto LAB_83c36c74;
          }
          if ((*(int *)(native_locals+0)) != 0x10) goto LAB_83c36c74;
          if ((*(int *)(native_locals+4)) == 0x68) {
            bVar1 = uVar14 == 0;
            uVar14 = 0;
            if (bVar1) goto LAB_83c36c90;
            (*(uint *)(native_locals+96)) = 0;
LAB_83c375dc:
            (*(uint *)(native_locals+92)) = 0;
            uVar13 = (*(uint *)(native_locals+96));
            goto LAB_83c37530;
          }
          if ((*(int *)(native_locals+4)) < 0x69) {
            if ((*(int *)(native_locals+4)) == 0x1c) {
LAB_83c37540:
              (*(int *)(native_locals+100)) = 0;
            }
            else if ((*(int *)(native_locals+4)) < 0x1d) {
              if ((*(int *)(native_locals+4)) == 1) {
                (*(uint *)(native_locals+92)) = 0xff;
                goto LAB_83c37540;
              }
            }
            else if ((((*(int *)(native_locals+4)) == 0x67) && ((*(uint *)(native_locals+92)) != 0)) &&
                    ((&DAT_83cdc5ef)[((*(uint *)(native_locals+96)) * 10 + (*(uint *)(native_locals+92))) * 0x14] != '\0')) {
              (*(uint *)(native_locals+92)) = (*(uint *)(native_locals+92)) - 1;
LAB_83c37598:
              (*(uint *)(native_locals+92)) = (*(uint *)(native_locals+92)) & 0xff;
            }
LAB_83c37530:
            (*(uint *)(native_locals+96)) = uVar13;
            piVar6 = (*(int (*)[8])(native_locals+16));
            uVar3 = 4;
            goto LAB_83c3746c;
          }
          if ((*(int *)(native_locals+4)) == 0x6a) {
            uVar3 = uVar14 * 2 + 1 & 0xff;
            bVar1 = (*(uint *)(native_locals+96)) != uVar3;
            (*(uint *)(native_locals+96)) = uVar3;
            if (bVar1) {
              iVar10 = uVar3 * 0x19;
LAB_83c37658:
              if ((&DAT_83cdc603)[iVar10 * 8] == '\0') goto LAB_83c37530;
              goto LAB_83c375dc;
            }
          }
          else {
            if (0x69 < (*(int *)(native_locals+4))) {
              if ((*(int *)(native_locals+4)) == 0x6c) {
                if (((*(uint *)(native_locals+92)) < 9) &&
                   ((&DAT_83cdc617)[((*(uint *)(native_locals+96)) * 10 + (*(uint *)(native_locals+92))) * 0x14] != '\0')) {
                  (*(uint *)(native_locals+92)) = (*(uint *)(native_locals+92)) + 1;
                  goto LAB_83c37598;
                }
              }
              else if ((*(int *)(native_locals+4)) == 0x6d) {
                bVar1 = uVar14 != 1;
                uVar14 = 1;
                if (bVar1) {
                  (*(uint *)(native_locals+96)) = 2;
                  goto LAB_83c375dc;
                }
                goto LAB_83c36c90;
              }
              goto LAB_83c37530;
            }
            uVar3 = (uVar14 & 0x7f) * 2;
            bVar1 = (*(uint *)(native_locals+96)) != uVar3;
            (*(uint *)(native_locals+96)) = uVar3;
            if (bVar1) {
              iVar10 = (uVar14 & 0x7f) * 0x32;
              goto LAB_83c37658;
            }
          }
        }
LAB_83c36c90:
      } while ((*(int *)(native_locals+100)) != 0);
      pcVar9 = &DAT_83cc1080 + (*(uint *)(native_locals+80));
      (*h1_gui->api_89c)(argument1);
      (*h1_gui->api_89c)(uVar2);
      if (*pcVar9 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+80)) * 0xc));
        *pcVar9 = '\0';
      }
      pcVar9 = &DAT_83cc1080 + (*(uint *)(native_locals+84));
      if (*pcVar9 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+84)) * 0xc));
        *pcVar9 = '\0';
      }
      pcVar9 = &DAT_83cc1080 + (*(uint *)(native_locals+88));
      if (*pcVar9 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+88)) * 0xc));
        *pcVar9 = '\0';
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
      resource_release(0x2715);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
      resource_release(0x2717);
      uVar2 = (*(uint *)(native_locals+92));
      if ((*(uint *)(native_locals+92)) != 0xff) {
        iVar10 = ((*(uint *)(native_locals+96)) * 10 + (*(uint *)(native_locals+92))) * 0x14;
        puVar12 = (ushort *)(&DAT_83cdc5f0 + iVar10);
        uVar2 = (uint)*puVar12;
        if (DAT_83c793e8 != uVar2) {
          game_83c15bf8();
          game_83c15cd8();
          game_83c3b738(*puVar12);
          DAT_83c793e8 = *puVar12;
          game_83c2c100(*(short *)(&DAT_83cdc5f2 + iVar10),*(short *)(&DAT_83cdc5f4 + iVar10));
          uVar2 = (*h1_system->api_60)();
        }
      }
    }
  }
  return uVar2;
LAB_83c373cc:
  uVar3 = uVar3 + 1 & 0xff;
  if (9 < uVar3) goto LAB_83c36c74;
  goto LAB_83c37394;
}
