#include "recovered.h"

uint game_83c080e4(int param_1)

{
  _Alignas(16) byte native_locals[208];
  bool bVar1;
  ushort uVar2;
  short sVar3;
  uint uVar4;
  uint argument1;
  int iVar5;
  int iVar6;
  char *pcVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
























  uVar4 = (*h1_gui->api_898)();
  if (uVar4 == 0) {
    uVar4 = 0;
  }
  else {
    (*h1_gui->api_900)(0x15f9fc,uVar4);
    (*h1_gui->api_8fc)(0,uVar4);
    (*h1_gui->api_908)(0,uVar4);
    argument1 = (*h1_gui->api_898)();
    if (argument1 == 0) {
      uVar4 = (*h1_gui->api_89c)(uVar4);
    }
    else {
      (*h1_gui->api_900)(0x15f9fc,argument1);
      (*(int *)(native_locals+92)) = 1;
      (*h1_gui->api_8fc)(0,argument1);
      (*(int *)(native_locals+96)) = 1;
      (*(uint *)(native_locals+100)) = 0xff;
      (*h1_gui->api_908)(0,argument1);
      (*(uint *)(native_locals+108)) = 0xff;
      (*(int *)(native_locals+104)) = 0;
      (*h1_gui->api_8a0)(argument1,0);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
      game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+48)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+84)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',9);
      (*(uint *)(native_locals+88)) = (uint)DAT_83c793a8;
      (*(uint *)(native_locals+112)) = 0;
      (*h1_gui->api_8a0)(uVar4,argument1);
      game_83c37b40(99,'\x01',0x11);
      uVar13 = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x12);
      (*(uint *)(native_locals+80)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x10);
      uVar2 = DAT_83c793a8;
      (*(uint *)(native_locals+132)) = (uint)*(ushort *)(param_1 + 0x1c);
      (*(int *)(native_locals+0)) = 0x144;
      (*(uint *)(native_locals+136)) = (uint)*(ushort *)(param_1 + 0x1e);
      (*(uint *)(native_locals+116)) = 0;
      (*(uint *)(native_locals+120)) = 0;
      (*(uint *)(native_locals+140)) = (uint)*(ushort *)(param_1 + 0x20);
      (*(uint *)(native_locals+124)) = 0;
      (*(uint *)(native_locals+128)) = 0;
      (*(uint *)(native_locals+144)) = (uint)*(ushort *)(param_1 + 0x22);
      uVar11 = (uint)DAT_83c793a8;
      uVar12 = (uint)*(ushort *)(param_1 + 0x72);
      (*(uint *)(native_locals+148)) = (uint)*(ushort *)(param_1 + 0x24);
      (*h1_gui->api_858)(0x144,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 2) {
          iVar9 = (int)(short)(*(undefined4 *)(native_locals+8));
          (*(uint *)(native_locals+100)) = 0xff;
          (*(int *)(native_locals+96)) = 1;
          iVar10 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
          if ((((DAT_83c6ab34 + 0x12e < iVar9) && (iVar9 < DAT_83c6ab34 + 0x14e)) &&
              (DAT_83c6ab36 + 3 < iVar10)) && (iVar10 < DAT_83c6ab36 + 0x18)) {
            (*(int *)(native_locals+0)) = 0x10;
            (*(uint *)(native_locals+4)) = 1;
            (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
            audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
          }
          else {
            if (((0x1de < iVar9 - 1U) || (iVar10 < 0xff)) || (uVar8 = 1, 0x10f < iVar10)) {
LAB_83c09410:
              uVar8 = 0;
              iVar5 = 0;
LAB_83c09428:
              iVar6 = (int)DAT_83c6ab34 + (int)*(short *)((int)&DAT_83c6ab88 + iVar5);
              if ((((iVar9 <= iVar6) || (iVar6 + 0x10 <= iVar9)) ||
                  (iVar5 = (int)DAT_83c6ab36 + (int)*(short *)((int)&DAT_83c6ab8a + iVar5),
                  iVar10 <= iVar5)) || (iVar5 + 0x10 <= iVar10)) goto LAB_83c0947c;
              switch(uVar8) {
              case 0:
                if (uVar12 == 0) goto LAB_83c083c8;
                uVar12 = uVar12 - 1;
                uVar8 = (*(uint *)(native_locals+112)) + 1;
                break;
              case 1:
                uVar8 = (*(uint *)(native_locals+112)) - 1;
                if ((*(uint *)(native_locals+112)) == 0) goto LAB_83c083c8;
                uVar12 = uVar12 + 1;
                break;
              case 2:
                if (uVar12 != 0) {
                  (*(uint *)(native_locals+116)) = (*(uint *)(native_locals+116)) + 1 & 0xffff;
                  uVar12 = uVar12 - 1;
                  game_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)(*(uint *)(native_locals+116)) + (short)(*(uint *)(native_locals+136));
                  goto LAB_83c09564;
                }
                goto LAB_83c083c8;
              case 3:
                if ((*(uint *)(native_locals+116)) != 0) {
                  (*(uint *)(native_locals+116)) = (*(uint *)(native_locals+116)) - 1 & 0xffff;
                  uVar12 = uVar12 + 1;
                  game_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)(*(uint *)(native_locals+116)) + (short)(*(uint *)(native_locals+136));
LAB_83c09564:
                  uVar12 = uVar12 & 0xffff;
                  *(short *)(param_1 + 0x1e) = sVar3;
                  goto LAB_83c094f0;
                }
                goto LAB_83c083c8;
              case 4:
                if (uVar12 != 0) {
                  (*(uint *)(native_locals+120)) = (*(uint *)(native_locals+120)) + 1 & 0xffff;
                  uVar12 = uVar12 - 1;
                  game_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)(*(uint *)(native_locals+120)) + (short)(*(uint *)(native_locals+140));
                  goto LAB_83c095e0;
                }
                goto LAB_83c083c8;
              case 5:
                if ((*(uint *)(native_locals+120)) != 0) {
                  (*(uint *)(native_locals+120)) = (*(uint *)(native_locals+120)) - 1 & 0xffff;
                  uVar12 = uVar12 + 1;
                  game_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)(*(uint *)(native_locals+120)) + (short)(*(uint *)(native_locals+140));
LAB_83c095e0:
                  uVar12 = uVar12 & 0xffff;
                  *(short *)(param_1 + 0x20) = sVar3;
                  goto LAB_83c094f0;
                }
                goto LAB_83c083c8;
              case 6:
                if (uVar12 != 0) {
                  (*(uint *)(native_locals+124)) = (*(uint *)(native_locals+124)) + 1 & 0xffff;
                  uVar12 = uVar12 - 1;
                  game_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)(*(uint *)(native_locals+124)) + (short)(*(uint *)(native_locals+144));
                  goto LAB_83c0965c;
                }
                goto LAB_83c083c8;
              case 7:
                if ((*(uint *)(native_locals+124)) != 0) {
                  (*(uint *)(native_locals+124)) = (*(uint *)(native_locals+124)) - 1 & 0xffff;
                  uVar12 = uVar12 + 1;
                  game_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)(*(uint *)(native_locals+124)) + (short)(*(uint *)(native_locals+144));
LAB_83c0965c:
                  uVar12 = uVar12 & 0xffff;
                  *(short *)(param_1 + 0x22) = sVar3;
                  goto LAB_83c094f0;
                }
                goto LAB_83c083c8;
              case 8:
                if (uVar12 != 0) {
                  (*(uint *)(native_locals+128)) = (*(uint *)(native_locals+128)) + 1 & 0xffff;
                  uVar12 = uVar12 - 1;
                  game_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)(*(uint *)(native_locals+128)) + (short)(*(uint *)(native_locals+148));
                  goto LAB_83c096d8;
                }
                goto LAB_83c083c8;
              case 9:
                if ((*(uint *)(native_locals+128)) != 0) {
                  (*(uint *)(native_locals+128)) = (*(uint *)(native_locals+128)) - 1 & 0xffff;
                  uVar12 = uVar12 + 1;
                  game_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)(*(uint *)(native_locals+128)) + (short)(*(uint *)(native_locals+148));
LAB_83c096d8:
                  uVar12 = uVar12 & 0xffff;
                  *(short *)(param_1 + 0x24) = sVar3;
                  goto LAB_83c094f0;
                }
                goto LAB_83c083c8;
              default:
                goto switchD_83c094ac_default;
              }
              (*(uint *)(native_locals+112)) = uVar8 & 0xffff;
              uVar12 = uVar12 & 0xffff;
              game_83c013b0(param_1,'\n','\0');
              *(short *)(param_1 + 0x1c) = (short)(*(uint *)(native_locals+112)) + (short)(*(uint *)(native_locals+132));
LAB_83c094f0:
              game_83c06774(param_1);
              game_83c013b0(param_1,'\n','\x01');
              goto LAB_83c083c8;
            }
            iVar5 = 4;
            do {
              if (((*(short *)(iVar5 + -0x7c39552c) < iVar9) &&
                  (iVar9 < *(short *)(iVar5 + -0x7c39552c) + 0x1a)) &&
                 ((*(short *)(iVar5 + -0x7c39552a) < iVar10 &&
                  (iVar10 < *(short *)(iVar5 + -0x7c39552a) + 0x12)))) break;
              uVar8 = uVar8 + 1 & 0xff;
              iVar5 = uVar8 << 2;
            } while (uVar8 < 8);
            if (6 < uVar8 - 1) goto LAB_83c09410;
            if ((uVar8 != 3) || ((*(int *)(native_locals+104)) != 0)) {
              (*(int *)(native_locals+0)) = 0x10;
              (*(uint *)(native_locals+4)) = 1;
              (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
              audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
              (*(uint *)(native_locals+108)) = uVar8;
              goto LAB_83c09410;
            }
            (*(int *)(native_locals+104)) = 1;
          }
        }
        else {
          if ((*(int *)(native_locals+0)) < 3) {
            iVar9 = (int)(short)(*(undefined4 *)(native_locals+8));
            if ((*(int *)(native_locals+0)) == 1) {
              iVar10 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
              if (((DAT_83c6ab34 + 0x91 < iVar9) && (iVar9 < DAT_83c6ab34 + 0xb0)) &&
                 ((DAT_83c6ab36 + 0x55 < iVar10 && (uVar8 = 0, iVar10 < DAT_83c6ab36 + 0xb8)))) {
                iVar5 = 0;
                do {
                  iVar6 = (int)DAT_83c6ab34 + (int)*(short *)((int)&DAT_83c6ab88 + iVar5);
                  if (((iVar6 < iVar9) && (iVar9 < iVar6 + 0x10)) &&
                     ((iVar5 = (int)DAT_83c6ab36 + (int)*(short *)((int)&DAT_83c6ab8a + iVar5),
                      iVar5 < iVar10 && (iVar10 < iVar5 + 0x10)))) {
                    (*(int *)(native_locals+96)) = 1;
                    (*(uint *)(native_locals+100)) = uVar8;
                    audio_play_sample(5,(*(int (*)[8])(native_locals+48)),1,1);
                  }
                  uVar8 = uVar8 + 1 & 0xff;
                  iVar5 = uVar8 << 2;
                } while (uVar8 < 10);
              }
            }
          }
          else if ((*(int *)(native_locals+0)) == 0x10) {
            if (DAT_83cc1032 == (*(uint *)(native_locals+4))) {
              (*(uint *)(native_locals+4)) = 1;
              (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
              goto switchD_83c094ac_default;
            }
            if ((*(uint *)(native_locals+4)) == 1) {
              (*(int *)(native_locals+92)) = 0;
              *(short *)(param_1 + 0x72) =
                   *(short *)(param_1 + 0x72) -
                   ((short)(*(uint *)(native_locals+112)) + (short)(*(uint *)(native_locals+116)) + (short)(*(uint *)(native_locals+120)) + (short)(*(uint *)(native_locals+124)) +
                   (short)(*(uint *)(native_locals+128)));
            }
          }
LAB_83c083c8:
          game_83c15d58(&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+96)) == 1) {
            (*h1_gui->api_8a0)(argument1,uVar4);
            resource_draw_blended((*(uint *)(native_locals+84)),0,0,0x1e0,0x110,0,0,argument1,0,0x28);
            resource_draw(uVar13,DAT_83c6ab34,DAT_83c6ab36,DAT_83c6ab38,DAT_83c6ab3a,0,0,argument1,1)
            ;
            resource_draw((*(uint *)(native_locals+88)),DAT_83c6aae0,DAT_83c6aae2,0x1a,0x12,DAT_83c6ab00,DAT_83c6ab02,
                         argument1,1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab3c,DAT_83c6ab36 + DAT_83c6ab3e,
                         (uint)*(ushort *)(param_1 + 0x1c),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab40,DAT_83c6ab36 + DAT_83c6ab42,
                         (uint)*(ushort *)(param_1 + 0x1e),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab44,DAT_83c6ab36 + DAT_83c6ab46,
                         (uint)*(ushort *)(param_1 + 0x20),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab48,DAT_83c6ab36 + DAT_83c6ab4a,
                         (uint)*(ushort *)(param_1 + 0x22),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab4c,DAT_83c6ab36 + DAT_83c6ab4e,
                         (uint)*(ushort *)(param_1 + 0x24),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab50,DAT_83c6ab36 + DAT_83c6ab52,
                         (uint)*(ushort *)(param_1 + 0x6c),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + (short)DAT_83c6ab54,DAT_83c6ab36 + FIELD2(DAT_83c6ab54,2),
                         (uint)*(ushort *)(param_1 + 0x38),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab58,DAT_83c6ab36 + DAT_83c6ab5a,
                         *(uint *)(param_1 + 0x3c),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,'\a','\x01'
                         ,'\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab5c,DAT_83c6ab36 + DAT_83c6ab5e,
                         (uint)*(ushort *)(param_1 + 0x62),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab60,DAT_83c6ab36 + DAT_83c6ab62,
                         (uint)*(ushort *)(param_1 + 0x4c),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab64,DAT_83c6ab36 + DAT_83c6ab66,
                         (uint)*(ushort *)(param_1 + 0x52),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab68,DAT_83c6ab36 + DAT_83c6ab6a,
                         (uint)*(ushort *)(param_1 + 0x58),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab6c,DAT_83c6ab36 + DAT_83c6ab6e,
                         (uint)*(ushort *)(param_1 + 0x6e),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab70,DAT_83c6ab36 + DAT_83c6ab72,uVar12,uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            game_83c16088(DAT_83c6ab34 + (short)DAT_83c6ab74,DAT_83c6ab36 + FIELD2(DAT_83c6ab74,2),
                         (*(uint *)(native_locals+112)),uVar2,DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',
                         argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab78,DAT_83c6ab36 + DAT_83c6ab7a,(*(uint *)(native_locals+116)),uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab7c,DAT_83c6ab36 + DAT_83c6ab7e,(*(uint *)(native_locals+120)),uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab80,DAT_83c6ab36 + DAT_83c6ab82,(*(uint *)(native_locals+124)),uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            game_83c16088(DAT_83c6ab34 + DAT_83c6ab84,DAT_83c6ab36 + DAT_83c6ab86,(*(uint *)(native_locals+128)),uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            (*(int *)(native_locals+96)) = 0;
            if ((*(uint *)(native_locals+100)) != 0xff) {
              resource_draw((*(uint *)(native_locals+80)),DAT_83c6ab34 + (&DAT_83c6ab88)[(*(uint *)(native_locals+100)) * 2],
                           DAT_83c6ab36 + (&DAT_83c6ab8a)[(*(uint *)(native_locals+100)) * 2],0x10,0x10,0,
                           ((ushort)(*(uint *)(native_locals+100)) & 1) * 0x11,argument1,0);
            }
            (*h1_gui->api_8a0)(0,argument1);
          }
        }
switchD_83c094ac_default:
      } while ((*(int *)(native_locals+92)) != 0);
      (*h1_gui->api_8a0)(0,uVar4);
      (*h1_gui->api_89c)(uVar4);
      (*h1_gui->api_89c)(argument1);
      if ((&DAT_83cc1080)[uVar13] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar13 * 0xc));
        (&DAT_83cc1080)[uVar13] = '\0';
      }
      pcVar7 = &DAT_83cc1080 + (*(uint *)(native_locals+80));
      if (*pcVar7 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+80)) * 0xc));
        *pcVar7 = '\0';
      }
      pcVar7 = &DAT_83cc1080 + (*(uint *)(native_locals+84));
      if (*pcVar7 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+84)) * 0xc));
        *pcVar7 = '\0';
      }
      if ((&DAT_83cc1080)[uVar11] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar11 * 0xc));
        (&DAT_83cc1080)[uVar11] = '\0';
      }
      pcVar7 = &DAT_83cc1080 + (*(uint *)(native_locals+88));
      if (*pcVar7 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+88)) * 0xc));
        *pcVar7 = '\0';
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
      resource_release(0x2715);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
      uVar4 = resource_release(0x2714);
      if ((((*(uint *)(native_locals+108)) - 1 & 0xff) < 7) && (uVar4 = 0x10, (*(uint *)(native_locals+108)) != 3)) {
        bVar1 = (*(uint *)(native_locals+108)) < 8;
        (*(int *)(native_locals+0)) = 0x10;
        switch((*(uint *)(native_locals+108))) {
        case 1:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc1034;
          break;
        case 2:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc1030;
          break;
        case 4:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc103c;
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
          /* The eight-way click location switch at 0x83c0859c.
           * Recovered directly from its six coordinate-building branches. */
          static const uint16_t button_x[8] = {0,0x2b,0x46,0,0x17c,0x19a,0x1b6,0x1d1};
          (*(undefined4 *)(native_locals+8)) = ((uint)(*(int16_t *)0x83c6aaceu + 8) << 16)
                     + *(int16_t *)0x83c6aaccu + button_x[(*(uint *)(native_locals+108))];
          uVar4 = (*h1_gui->api_858)(2,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
          return uVar4;
        }
        uVar4 = (*h1_gui->api_858)(2,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
      }
    }
  }
  return uVar4;
LAB_83c0947c:
  uVar8 = uVar8 + 1 & 0xff;
  iVar5 = uVar8 << 2;
  if (9 < uVar8) goto switchD_83c094ac_default;
  goto LAB_83c09428;
}
