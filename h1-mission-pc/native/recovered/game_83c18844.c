#include "recovered.h"

uint game_83c18844(void)

{
  _Alignas(16) byte native_locals[144];
  bool bVar1;
  bool bVar2;
  uint argument1;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;








  (*(int *)(native_locals+80)) = 0;
  bVar2 = true;
  argument1 = (*h1_gui->api_898)();
  (*(uint *)(native_locals+84)) = 0xff;
  bVar1 = false;
  uVar3 = 4;
  if (argument1 != 0) {
    (*h1_gui->api_900)(0x15f9fc,argument1);
    (*h1_gui->api_8fc)(0,argument1);
    (*h1_gui->api_908)(0,argument1);
    game_83c3c1cc(0x2713,(*(int (*)[8])(native_locals+16)));
    game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+48)));
    audio_play_sample(5,(*(int (*)[8])(native_locals+48)),1,1);
    (*h1_gui->api_8a0)(argument1,0);
    game_83c37b40(99,'\x01',0x14);
    uVar10 = (uint)DAT_83c793a8;
    resource_draw_blended(uVar10,0,0,0x1e0,0x110,0,0,0,0,0x28);
    game_83c37b40(99,'\x01',9);
    uVar11 = (uint)DAT_83c793a8;
    resource_draw(uVar11,DAT_83c6aaec,DAT_83c6aaee,0x1a,0x12,DAT_83c6ab0c,DAT_83c6ab0e,0,1);
    game_83c37b40(99,'\x01',0x1b);
    uVar9 = (uint)DAT_83c793a8;
    resource_draw(uVar9,DAT_83c6aa30,DAT_83c6aa32,DAT_83c6aa34,DAT_83c6aa36,0,0,0,1);
    game_83c37b40(99,'\x01',0x1c);
    uVar8 = (uint)DAT_83c793a8;
    resource_draw(uVar8,DAT_83c6aa30 + 0x14,DAT_83c6aa32 + 8,0x6b,0x27,0,0,0,1);
    uVar3 = 0;
    do {
      (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
      if ((*(int *)(native_locals+0)) == 2) {
        iVar4 = (int)(short)(*(undefined4 *)(native_locals+8));
        iVar6 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
        uVar7 = 0;
        do {
          if ((((DAT_83c6aa30 + 0x14 < iVar4) && (iVar4 < DAT_83c6aa30 + 0x7f)) &&
              (iVar5 = (int)(short)DAT_83c6aa32 + uVar7 * 0x2a, iVar5 + 8 < iVar6)) &&
             (iVar6 < iVar5 + 0x2f)) {
            bVar2 = false;
            uVar3 = uVar7;
            break;
          }
          uVar7 = uVar7 + 1 & 0xff;
        } while (uVar7 < 4);
        if (((iVar4 - 1U < 0x1df) && (0xfe < iVar6)) && (uVar7 = 1, iVar6 < 0x110)) {
          iVar5 = 4;
          do {
            if (((*(short *)(iVar5 + -0x7c39552c) < iVar4) &&
                (iVar4 < *(short *)(iVar5 + -0x7c39552c) + 0x1a)) &&
               ((*(short *)(iVar5 + -0x7c39552a) < iVar6 &&
                (iVar6 < *(short *)(iVar5 + -0x7c39552a) + 0x12)))) break;
            uVar7 = uVar7 + 1 & 0xff;
            iVar5 = uVar7 << 2;
          } while (uVar7 < 8);
          if (uVar7 - 1 < 7) {
            if ((uVar7 != 6) || ((*(int *)(native_locals+80)) != 0)) {
              (*(int *)(native_locals+0)) = 0x10;
              (*(uint *)(native_locals+4)) = 1;
              (*(uint *)(native_locals+84)) = uVar7;
              (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
              goto LAB_83c18ff0;
            }
            (*(int *)(native_locals+80)) = 1;
            goto LAB_83c18acc;
          }
        }
LAB_83c18f10:
        game_83c15d58(&(*(int *)(native_locals+0)));
        if (bVar1) {
          resource_draw(uVar9,DAT_83c6aa30,DAT_83c6aa32,DAT_83c6aa34,DAT_83c6aa36,0,0,0,1);
          bVar1 = false;
          resource_draw(uVar8,DAT_83c6aa30 + 0x14,
                       (short)(((uint)DAT_83c6aa32 + uVar3 * 0x2a + 8) * 0x10000 >> 0x10),0x6b,0x27,
                       0,(short)uVar3 * 0x28,0,1);
        }
      }
      else if ((*(int *)(native_locals+0)) < 3) {
        if ((*(int *)(native_locals+0)) == 1) {
          uVar7 = 0;
          do {
            if ((((DAT_83c6aa30 + 0x14 < (int)(short)(*(undefined4 *)(native_locals+8))) &&
                 ((int)(short)(*(undefined4 *)(native_locals+8)) < DAT_83c6aa30 + 0x7f)) &&
                (iVar4 = (int)(short)DAT_83c6aa32 + uVar7 * 0x2a, iVar4 + 8 < (int)FIELD2((*(undefined4 *)(native_locals+8)),2)))
               && ((int)FIELD2((*(undefined4 *)(native_locals+8)),2) < iVar4 + 0x2f)) {
              bVar1 = true;
              uVar3 = uVar7;
              goto LAB_83c18ff0;
            }
            uVar7 = uVar7 + 1 & 0xff;
          } while (uVar7 < 4);
          goto LAB_83c18f10;
        }
      }
      else if ((*(int *)(native_locals+0)) == 0x10) {
        if ((*(uint *)(native_locals+4)) == 0x67) {
LAB_83c19078:
          iVar4 = uVar3 + 3;
LAB_83c19080:
          uVar3 = iVar4 + (iVar4 >> 2) * -4 & 0xff;
          bVar1 = true;
        }
        else if ((int)(*(uint *)(native_locals+4)) < 0x68) {
          if ((*(uint *)(native_locals+4)) == 1) {
            bVar2 = false;
            uVar3 = 0xfe;
          }
          else if ((*(uint *)(native_locals+4)) == 0x1c) {
            bVar2 = false;
          }
        }
        else {
          if ((*(uint *)(native_locals+4)) == 0x6a) {
LAB_83c190a8:
            iVar4 = uVar3 + 1;
            goto LAB_83c19080;
          }
          if ((int)(*(uint *)(native_locals+4)) < 0x6b) {
            if ((*(uint *)(native_locals+4)) == 0x69) goto LAB_83c19078;
          }
          else if ((*(uint *)(native_locals+4)) == 0x6c) goto LAB_83c190a8;
        }
LAB_83c18ff0:
        audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
        goto LAB_83c18f10;
      }
LAB_83c18acc:
    } while (bVar2);
    (*h1_gui->api_8a0)(0,argument1);
    (*h1_gui->api_89c)(argument1);
    if ((&DAT_83cc1080)[uVar10] != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar10 * 0xc));
      (&DAT_83cc1080)[uVar10] = '\0';
    }
    if ((&DAT_83cc1080)[uVar9] != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar9 * 0xc));
      (&DAT_83cc1080)[uVar9] = '\0';
    }
    if ((&DAT_83cc1080)[uVar8] != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar8 * 0xc));
      (&DAT_83cc1080)[uVar8] = '\0';
    }
    if ((&DAT_83cc1080)[uVar11] != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar11 * 0xc));
      (&DAT_83cc1080)[uVar11] = '\0';
    }
    audio_play_sample(4,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
    resource_release(0x2713);
    audio_play_sample(5,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
    resource_release(0x2714);
    if ((((*(uint *)(native_locals+84)) - 1 & 0xff) < 7) && ((*(uint *)(native_locals+84)) != 6)) {
      bVar1 = (*(uint *)(native_locals+84)) < 8;
      (*(int *)(native_locals+0)) = 0x10;
      switch((*(uint *)(native_locals+84))) {
      case 1:
        (*(uint *)(native_locals+4)) = (uint)DAT_83cc1034;
        break;
      case 2:
        (*(uint *)(native_locals+4)) = (uint)DAT_83cc1030;
        break;
      case 3:
        (*(uint *)(native_locals+4)) = (uint)DAT_83cc1032;
        break;
      case 4:
        (*(uint *)(native_locals+4)) = (uint)DAT_83cc103c;
        break;
      case 5:
        (*(uint *)(native_locals+4)) = (uint)DAT_83cc103a;
        break;
      case 7:
        (*(uint *)(native_locals+4)) = (uint)DAT_83cc1044;
      }
      (*h1_gui->api_858)(0x10,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
      (*(int *)(native_locals+0)) = 2;
      if (bVar1) {
                    /* WARNING: Switch is manually overridden */
        switch((*(uint *)(native_locals+84))) {
        case 1:
          (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x2a;
          break;
        case 2:
          (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x46;
          break;
        case 3:
          (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 100;
          break;
        case 4:
          (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x17c;
          break;
        case 5:
          (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x19a;
          break;
        case 7:
          (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x1d1;
        }
      }
      (*h1_gui->api_858)(2,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
    }
  }
  return uVar3;
}
