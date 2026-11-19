#include "recovered.h"

uint game_83c142e8(void)

{
  _Alignas(16) byte native_locals[200];
  bool bVar1;
  uint uVar2;
  uint argument1;
  int iVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  undefined *puVar7;
  int iVar8;
  char *pcVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;















  uVar2 = (*h1_gui->api_898)();
  if (uVar2 == 0) {
    uVar2 = 0;
  }
  else {
    (*h1_gui->api_900)(0x15f9fc,uVar2);
    (*h1_gui->api_8fc)(0,uVar2);
    (*h1_gui->api_908)(0,uVar2);
    argument1 = (*h1_gui->api_898)();
    if (argument1 != 0) {
      (*h1_gui->api_900)(0x15f9fc,argument1);
      uVar13 = 0;
      (*h1_gui->api_8fc)(0,argument1);
      (*h1_gui->api_908)(0,argument1);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+48)));
      game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+80)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+116)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x15);
      (*(uint *)(native_locals+112)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xf);
      uVar14 = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',9);
      (*(uint *)(native_locals+120)) = (uint)DAT_83c793a8;
      (*(uint *)(native_locals+128)) = 0;
      (*h1_gui->api_8a0)(argument1,0);
      (*h1_gui->api_8a0)(uVar2,argument1);
      game_83c15564();
      DAT_83c79470 = 0;
      (*(int *)(native_locals+140)) = 1;
      (*(uint *)(native_locals+132)) = 0xff;
      (*(int *)(native_locals+136)) = 0;
      (*(uint *)(native_locals+124)) = 0xff;
LAB_83c14538:
      (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
      if ((*(int *)(native_locals+0)) == 2) {
        iVar8 = (int)(short)(*(undefined4 *)(native_locals+8));
        (*(uint *)(native_locals+132)) = 0xff;
        (*(int *)(native_locals+140)) = 1;
        iVar11 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
        if (((((short)DAT_83c6b048 + 0x131 < iVar8) && (iVar8 < (short)DAT_83c6b048 + 0x14b)) &&
            ((short)DAT_83c6b04a + 3 < iVar11)) && (iVar11 < (short)DAT_83c6b04a + 0x13)) {
          (*(int *)(native_locals+0)) = 0x10;
          (*(uint *)(native_locals+4)) = 1;
          (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
          audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
          goto LAB_83c14538;
        }
        if (((iVar8 - 1U < 0x1df) && (0xfe < iVar11)) && (uVar10 = 1, iVar11 < 0x110)) {
          iVar3 = 4;
          do {
            if (((*(short *)(iVar3 + -0x7c39552c) < iVar8) &&
                (iVar8 < *(short *)(iVar3 + -0x7c39552c) + 0x1a)) &&
               ((*(short *)(iVar3 + -0x7c39552a) < iVar11 &&
                (iVar11 < *(short *)(iVar3 + -0x7c39552a) + 0x12)))) break;
            uVar10 = uVar10 + 1 & 0xff;
            iVar3 = uVar10 << 2;
          } while (uVar10 < 8);
          if (uVar10 - 1 < 7) {
            if ((uVar10 == 4) && ((*(int *)(native_locals+136)) == 0)) {
              (*(int *)(native_locals+136)) = 1;
              goto LAB_83c14538;
            }
            (*(int *)(native_locals+0)) = 0x10;
            (*(uint *)(native_locals+4)) = 1;
            (*(uint *)(native_locals+124)) = uVar10;
            (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
            audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
          }
        }
        uVar10 = 0;
        iVar3 = 0;
        do {
          iVar4 = (int)(short)DAT_83c6b048 + (int)*(short *)((int)&DAT_83c6b050 + iVar3);
          if ((((iVar4 < iVar8) && (iVar8 < iVar4 + *(short *)((int)&DAT_83c6b054 + iVar3))) &&
              (iVar4 = (int)(short)DAT_83c6b04a + (int)*(short *)((int)&DAT_83c6b052 + iVar3),
              iVar4 < iVar11)) && (iVar11 < iVar4 + *(short *)((int)&DAT_83c6b056 + iVar3))) break;
          uVar10 = uVar10 + 1 & 0xff;
          iVar3 = uVar10 << 3;
        } while (uVar10 < 2);
        if (uVar10 == 0) {
          uVar10 = uVar13 - 1;
          if (uVar13 != 0) goto LAB_83c15500;
        }
        else if ((uVar10 == 1) && (uVar13 < 0x20)) {
          uVar10 = uVar13 + 1;
LAB_83c15500:
          uVar13 = uVar10 & 0xff;
        }
      }
      else if ((*(int *)(native_locals+0)) < 3) {
        iVar8 = (int)(short)(*(undefined4 *)(native_locals+8));
        if ((*(int *)(native_locals+0)) == 1) {
          iVar11 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
          uVar10 = 0;
          do {
            if ((((short)DAT_83c6b048 + 0xd < iVar8) && (iVar8 < (short)DAT_83c6b048 + 0x94)) &&
               ((iVar3 = uVar10 * 0x15 + (short)DAT_83c6b04a + 0x2c, iVar3 < iVar11 &&
                (iVar11 < iVar3 + 0x15)))) {
              if (uVar10 < 8) {
                audio_play_sample(6,(*(int (*)[8])(native_locals+80)),1,1);
                (*(int *)(native_locals+140)) = 1;
                (*(uint *)(native_locals+128)) = uVar10;
              }
              break;
            }
            uVar10 = uVar10 + 1 & 0xff;
          } while (uVar10 < 8);
          (*(uint *)(native_locals+132)) = 0xff;
          uVar10 = 0;
          iVar3 = 0;
          do {
            iVar4 = (int)(short)DAT_83c6b048 + (int)*(short *)((int)&DAT_83c6b050 + iVar3);
            if ((((iVar4 < iVar8) && (iVar8 < iVar4 + *(short *)((int)&DAT_83c6b054 + iVar3))) &&
                (iVar4 = (int)(short)DAT_83c6b04a + (int)*(short *)((int)&DAT_83c6b052 + iVar3),
                iVar4 < iVar11)) && (iVar11 < iVar4 + *(short *)((int)&DAT_83c6b056 + iVar3))) {
              uVar12 = 5;
              piVar6 = (*(int (*)[8])(native_locals+48));
              (*(int *)(native_locals+140)) = 1;
              (*(uint *)(native_locals+132)) = uVar10;
              goto LAB_83c151a8;
            }
            uVar10 = uVar10 + 1 & 0xff;
            iVar3 = uVar10 << 3;
          } while (uVar10 < 2);
        }
      }
      else if ((*(int *)(native_locals+0)) == 0x10) {
        if (DAT_83cc103c != (*(uint *)(native_locals+4))) {
          if ((*(uint *)(native_locals+4)) == 0x69) {
LAB_83c15240:
            if ((*(uint *)(native_locals+128)) == 0) {
              if (uVar13 == 0) goto LAB_83c14538;
              uVar13 = uVar13 - 1 & 0xff;
            }
            else {
              (*(uint *)(native_locals+128)) = (*(uint *)(native_locals+128)) - 1 & 0xff;
            }
            (*(int *)(native_locals+140)) = 1;
          }
          else if ((int)(*(uint *)(native_locals+4)) < 0x6a) {
            if ((*(uint *)(native_locals+4)) == 1) {
              audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
              uVar13 = 0;
              (*h1_gui->api_8a0)(0,uVar2);
              (*h1_gui->api_89c)(uVar2);
              (*h1_gui->api_89c)(argument1);
              iVar8 = 0;
              do {
                resource_release((uint)*(ushort *)((int)&DAT_83cc56a0 + iVar8));
                uVar13 = uVar13 + 1 & 0xff;
                iVar8 = uVar13 << 4;
              } while (uVar13 < 0x28);
              pcVar9 = &DAT_83cc1080 + (*(uint *)(native_locals+112));
              if (*pcVar9 != '\0') {
                (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+112)) * 0xc));
                *pcVar9 = '\0';
              }
              pcVar9 = &DAT_83cc1080 + (*(uint *)(native_locals+116));
              if (*pcVar9 != '\0') {
                (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+116)) * 0xc));
                *pcVar9 = '\0';
              }
              if ((&DAT_83cc1080)[uVar14] != '\0') {
                (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar14 * 0xc));
                (&DAT_83cc1080)[uVar14] = '\0';
              }
              pcVar9 = &DAT_83cc1080 + (*(uint *)(native_locals+120));
              if (*pcVar9 != '\0') {
                (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+120)) * 0xc));
                *pcVar9 = '\0';
              }
              audio_play_sample(4,(int *)0x0,0,0);
              (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
              resource_release(0x2715);
              audio_play_sample(5,(int *)0x0,0,0);
              (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
              resource_release(0x2717);
              audio_play_sample(6,(int *)0x0,0,0);
              (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+80)));
              resource_release(0x2716);
              if (6 < ((*(uint *)(native_locals+124)) - 1 & 0xff)) {
                return (*(uint *)(native_locals+124));
              }
              if ((*(uint *)(native_locals+124)) == 4) {
                return 4;
              }
              bVar1 = (*(uint *)(native_locals+124)) < 8;
              (*(int *)(native_locals+0)) = 0x10;
              switch((*(uint *)(native_locals+124))) {
              case 1:
                (*(uint *)(native_locals+4)) = (uint)DAT_83cc1034;
                break;
              case 2:
                (*(uint *)(native_locals+4)) = (uint)DAT_83cc1030;
                break;
              case 3:
                (*(uint *)(native_locals+4)) = (uint)DAT_83cc1032;
                break;
              case 5:
                (*(uint *)(native_locals+4)) = (uint)DAT_83cc103a;
                break;
              case 6:
                (*(uint *)(native_locals+4)) = 1;
                break;
              case 7:
                (*(uint *)(native_locals+4)) = (uint)DAT_83cc1044;
              }
              (*h1_gui->api_858)(0x10,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
              (*(int *)(native_locals+0)) = 2;
              if (bVar1) {
                    /* WARNING: Switch is manually overridden */
                switch((*(uint *)(native_locals+124))) {
                case 1:
                  (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x2a;
                  break;
                case 2:
                  (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x46;
                  break;
                case 3:
                  (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 100;
                  break;
                case 5:
                  (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x19a;
                  break;
                case 6:
                  (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x1b6;
                  break;
                case 7:
                  (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x1d1;
                }
              }
              uVar2 = (*h1_gui->api_858)(2,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
              return uVar2;
            }
            if ((*(uint *)(native_locals+4)) == 0x67) goto LAB_83c15240;
          }
          else if (((*(uint *)(native_locals+4)) == 0x6a) || ((*(uint *)(native_locals+4)) == 0x6c)) {
            if ((*(uint *)(native_locals+128)) < 7) {
              (*(uint *)(native_locals+128)) = (*(uint *)(native_locals+128)) + 1 & 0xff;
            }
            else {
              if (0x1f < uVar13) goto LAB_83c14538;
              uVar13 = uVar13 + 1 & 0xff;
            }
            (*(int *)(native_locals+140)) = 1;
          }
          uVar12 = 6;
          piVar6 = (*(int (*)[8])(native_locals+80));
LAB_83c151a8:
          audio_play_sample(uVar12,piVar6,1,1);
          goto LAB_83c14574;
        }
        (*(uint *)(native_locals+4)) = 1;
        (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
        goto LAB_83c14538;
      }
LAB_83c14574:
      if (((*(int *)(native_locals+0)) == 0x10) && ((uint)DAT_83cc1050 == ((*(uint *)(native_locals+4)) & 0xffff))) {
        game_83c15970();
      }
      if ((*(int *)(native_locals+140)) == 1) {
        (*(int *)(native_locals+140)) = 0;
        (*h1_gui->api_8a0)(argument1,uVar2);
        resource_draw_blended((*(uint *)(native_locals+116)),0,0,0x1e0,0x110,0,0,argument1,0,0x28);
        resource_draw((*(uint *)(native_locals+120)),DAT_83c6aae4,DAT_83c6aae6,0x1a,0x12,DAT_83c6ab04,DAT_83c6ab06,
                     argument1,1);
        resource_draw((*(uint *)(native_locals+112)),DAT_83c6b048,DAT_83c6b04a,DAT_83c6b04c,DAT_83c6b04e,0,0,argument1,1);
        resource_draw(uVar14,DAT_83c6b048 + 0x95,
                     (short)(((uint)DAT_83c6b04a + uVar13 * 4 + 0x37) * 0x10000 >> 0x10),
                     DAT_83c6ac28,DAT_83c6ac2a,DAT_83c6ac24,DAT_83c6ac26,argument1,0);
        if ((*(uint *)(native_locals+132)) != 0xff) {
          resource_draw(uVar14,DAT_83c6b048 + (&DAT_83c6b050)[(*(uint *)(native_locals+132)) * 4],
                       DAT_83c6b04a + (&DAT_83c6b052)[(*(uint *)(native_locals+132)) * 4],(&DAT_83c6b054)[(*(uint *)(native_locals+132)) * 4],
                       (&DAT_83c6b056)[(*(uint *)(native_locals+132)) * 4],(&DAT_83c6ac0c)[(*(uint *)(native_locals+132)) * 8],
                       (&DAT_83c6ac0e)[(*(uint *)(native_locals+132)) * 8],argument1,0);
        }
        uVar12 = 0;
        uVar10 = uVar13;
        do {
          if ((&DAT_83cc56a0)[uVar10 * 8] == 0) {
            (*h1_gui->api_900)(0xffffff,argument1);
            uVar10 = (uint)DAT_83c6b048;
            iVar8 = game_83c50d94(&DAT_83c6a648);
            iVar8 = uVar10 + 0xd + (iVar8 * -6 + 0x87U >> 1);
            puVar7 = &DAT_83c6a648;
          }
          else {
            uVar5 = 0xff00;
            if ((&DAT_83cc56a2)[uVar10 * 0x10] != '\x01') {
              uVar5 = 0xff;
            }
            (*h1_gui->api_900)(uVar5,argument1);
            uVar5 = (uint)DAT_83c6b048;
            iVar8 = game_83c50d94((char *)(&DAT_83cc56a8)[uVar10 * 4]);
            iVar8 = uVar5 + 0xd + (iVar8 * -6 + 0x87U >> 1);
            puVar7 = (undefined *)(&DAT_83cc56a8)[uVar10 * 4];
          }
          (*h1_gui->api_914)(iVar8 * 0x10000 >> 0x10,
                             (int)((uVar12 * 0x15 + DAT_83c6b04a + 0x2c) * 0x10000) >> 0x10,
                             (uint)puVar7,argument1,1);
          uVar12 = uVar12 + 1 & 0xff;
          uVar10 = uVar13 + uVar12;
        } while (uVar12 < 8);
        iVar8 = (*(uint *)(native_locals+128)) * 0x15 + DAT_83c6b04a + 0x2c;
        (*h1_gui->api_8e0)((int)((DAT_83c6b048 + 0xd) * 0x10000) >> 0x10,
                           (iVar8 + -5) * 0x10000 >> 0x10,
                           (int)((DAT_83c6b048 + 0x93) * 0x10000) >> 0x10,
                           (iVar8 + 0x10) * 0x10000 >> 0x10,0xffffff,0,argument1);
        iVar8 = uVar13 + (*(uint *)(native_locals+128));
        if ((&DAT_83cc56a2)[iVar8 * 0x10] == '\x01') {
          if ((&DAT_83cc56a3)[iVar8 * 0x10] == '\x03') {
            (*h1_gui->api_900)(0,argument1);
            game_83c12f20(DAT_83c6b048 + 0xb0,DAT_83c6b04a + 0x3a,DAT_83c6b048 + 0x147,
                         DAT_83c6b04a + 0xd3,-0x7c3959d0,'\0',argument1,'\0',1);
            (*h1_gui->api_900)(0x808080,argument1);
            puVar7 = &DAT_83c6a630;
          }
          else {
            (*h1_gui->api_900)(0,argument1);
            game_83c12f20(DAT_83c6b048 + 0xb0,DAT_83c6b04a + 0x3a,DAT_83c6b048 + 0x147,
                         DAT_83c6b04a + 0xd3,-0x7c3959e0,'\0',argument1,'\0',1);
            (*h1_gui->api_900)(0x808080,argument1);
            puVar7 = &DAT_83c6a620;
          }
        }
        else {
          (*h1_gui->api_900)(0,argument1);
          game_83c12f20(DAT_83c6b048 + 0xb0,DAT_83c6b04a + 0x3a,DAT_83c6b048 + 0x147,
                       DAT_83c6b04a + 0xd3,(&DAT_83cc56ac)[iVar8 * 4],'\0',argument1,'\0',1);
          (*h1_gui->api_900)(0x87a0be,argument1);
          puVar7 = (undefined *)(&DAT_83cc56ac)[iVar8 * 4];
        }
        game_83c12f20(DAT_83c6b048 + 0xae,DAT_83c6b04a + 0x38,DAT_83c6b048 + 0x145,
                     DAT_83c6b04a + 0xd1,(int)puVar7,'\0',argument1,'\0',1);
        (*h1_gui->api_900)(0xffffff,argument1);
        (*h1_gui->api_8a0)(0,argument1);
      }
      goto LAB_83c14538;
    }
    uVar2 = (*h1_gui->api_89c)(uVar2);
  }
  return uVar2;
}
