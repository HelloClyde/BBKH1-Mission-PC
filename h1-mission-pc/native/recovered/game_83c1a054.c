#include "recovered.h"

uint game_83c1a054(void)

{
  _Alignas(16) byte native_locals[184];
  char cVar1;
  uint argument1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;










  argument1 = (*h1_gui->api_898)();
  uVar2 = 0;
  if (argument1 != 0) {
    (*h1_gui->api_900)(0x15f9fc,argument1);
    uVar2 = 0;
    uVar10 = 0xff;
    (*h1_gui->api_8fc)(0,argument1);
    (*(uint *)(native_locals+120)) = 0x2aaa0000;
    (*h1_gui->api_908)(0,argument1);
    game_83c37b40(99,'\x01',4);
    uVar8 = (uint)DAT_83c793a8;
    game_83c37b40(99,'\x01',0x1e);
    uVar9 = (uint)DAT_83c793a8;
    game_83c3c1cc(0x2713,(*(int (*)[8])(native_locals+16)));
    game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+48)));
    game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+80)));
    (*(int *)(native_locals+0)) = 0x144;
    (*h1_gui->api_858)(0x144,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
    (*(int *)(native_locals+112)) = 1;
    (*(uint *)(native_locals+120)) = (*(uint *)(native_locals+120)) | 0xaaab;
    (*(int *)(native_locals+116)) = 1;
    do {
      (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
      cVar1 = (char)uVar2;
      if ((*(int *)(native_locals+0)) == 2) {
        uVar10 = 0xff;
        (*(int *)(native_locals+116)) = 1;
        uVar5 = 0;
        iVar6 = 0;
        do {
          if (((((int)*(short *)((int)&DAT_83c6ace4 + iVar6) < (int)(short)(*(undefined4 *)(native_locals+8))) &&
               ((int)(short)(*(undefined4 *)(native_locals+8)) <
                (int)*(short *)((int)&DAT_83c6ace4 + iVar6) +
                (int)*(short *)((int)&DAT_83c6ace8 + iVar6))) &&
              ((int)*(short *)((int)&DAT_83c6ace6 + iVar6) < (int)FIELD2((*(undefined4 *)(native_locals+8)),2))) &&
             ((int)FIELD2((*(undefined4 *)(native_locals+8)),2) <
              (int)*(short *)((int)&DAT_83c6ace6 + iVar6) +
              (int)*(short *)((int)&DAT_83c6acea + iVar6))) break;
          uVar5 = uVar5 + 1 & 0xff;
          iVar6 = uVar5 << 3;
        } while (uVar5 < 3);
        if (uVar5 == 1) {
          uVar2 = 0;
          break;
        }
        if (uVar5 < 2) {
          if (((uVar5 == 0) && (uVar2 != 0xff)) &&
             (uVar5 = game_83c1a974(cVar1 + '\x01'), uVar5 != 0)) {
            game_83c1ab24(cVar1 + '\x01');
          }
        }
        else if (((uVar5 == 2) && (uVar2 != 0xff)) &&
                (uVar5 = game_83c1a974(cVar1 + '\x01'), uVar5 != 0)) {
LAB_83c1a654:
          uVar2 = uVar2 + 1 & 0xff;
          break;
        }
      }
      else if ((*(int *)(native_locals+0)) < 3) {
        iVar6 = (int)(short)(*(undefined4 *)(native_locals+8));
        if ((*(int *)(native_locals+0)) == 1) {
          iVar7 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
          uVar5 = 0;
          do {
            iVar3 = (uVar5 & 1) * 0xa6;
            if ((((iVar3 + 0x2a < iVar6) && (iVar6 < iVar3 + 0xc4)) &&
                (iVar3 = (uVar5 >> 1) * 0x15, iVar3 + 0x41 < iVar7)) && (iVar7 < iVar3 + 0x56)) {
              audio_play_sample(6,(*(int (*)[8])(native_locals+80)),1,1);
              (*(int *)(native_locals+116)) = 1;
              uVar2 = uVar5;
              break;
            }
            uVar5 = uVar5 + 1 & 0xff;
          } while (uVar5 < 0xc);
          uVar5 = 0;
          iVar3 = 0;
          do {
            if (((*(short *)((int)&DAT_83c6ace4 + iVar3) < iVar6) &&
                (iVar6 < (int)*(short *)((int)&DAT_83c6ace4 + iVar3) +
                         (int)*(short *)((int)&DAT_83c6ace8 + iVar3))) &&
               ((*(short *)((int)&DAT_83c6ace6 + iVar3) < iVar7 &&
                (iVar7 < (int)*(short *)((int)&DAT_83c6ace6 + iVar3) +
                         (int)*(short *)((int)&DAT_83c6acea + iVar3))))) {
              if (uVar5 == 0) {
                uVar10 = 5;
                piVar4 = (*(int (*)[8])(native_locals+48));
              }
              else {
                uVar10 = 4;
                piVar4 = (*(int (*)[8])(native_locals+16));
              }
              audio_play_sample(uVar10,piVar4,1,1);
              (*(int *)(native_locals+116)) = 1;
              uVar10 = uVar5;
              break;
            }
            uVar5 = uVar5 + 1 & 0xff;
            iVar3 = uVar5 << 3;
          } while (uVar5 < 3);
          if ((*(int *)(native_locals+116)) != 1) {
            uVar2 = 0xff;
            uVar10 = 0xff;
          }
        }
      }
      else if ((*(int *)(native_locals+0)) == 0x10) {
        if ((*(uint *)(native_locals+4)) == 0x69) {
          iVar6 = uVar2 + 0xb;
LAB_83c1a5fc:
          (*(int *)(native_locals+116)) = 1;
          uVar2 = iVar6 + (int)((longlong)iVar6 * (longlong)(int)(*(uint *)(native_locals+120)) >> 0x21) * -0xc & 0xff;
        }
        else {
          if (0x69 < (int)(*(uint *)(native_locals+4))) {
            if ((*(uint *)(native_locals+4)) == 0x6a) {
              iVar6 = uVar2 + 1;
            }
            else {
              if ((*(uint *)(native_locals+4)) != 0x6c) goto LAB_83c1a5e0;
              iVar6 = uVar2 + 2;
            }
            goto LAB_83c1a5fc;
          }
          if ((*(uint *)(native_locals+4)) == 0x1c) {
            if ((uVar2 != 0xff) && (uVar5 = game_83c1a974(cVar1 + '\x01'), uVar5 != 0))
            goto LAB_83c1a654;
          }
          else if ((*(uint *)(native_locals+4)) == 0x67) {
            iVar6 = uVar2 + 10;
            goto LAB_83c1a5fc;
          }
        }
LAB_83c1a5e0:
        audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
      }
      else if (((*(int *)(native_locals+0)) == 0x12) && ((*(uint *)(native_locals+4)) == 1)) {
        uVar2 = 0;
        (*(int *)(native_locals+112)) = 0;
      }
      game_83c15d58(&(*(int *)(native_locals+0)));
      if ((*(int *)(native_locals+116)) == 1) {
        resource_draw(uVar8,0,0,0x1e0,0x110,0,0,argument1,0);
        game_83c1a77c(argument1);
        (*(int *)(native_locals+116)) = 0;
        if (uVar2 != 0xff) {
          iVar6 = (uVar2 & 1) * 0xa6;
          iVar7 = (uVar2 >> 1) * 0x15;
          (*h1_gui->api_8e0)(iVar6 + 0x2a,iVar7 + 0x41,iVar6 + 0xc4,iVar7 + 0x56,0xffffff,0,
                             argument1);
        }
        if (uVar10 != 0xff) {
          resource_draw(uVar9,(&DAT_83c6ace4)[uVar10 * 4],(&DAT_83c6ace6)[uVar10 * 4],
                       (&DAT_83c6ace8)[uVar10 * 4],(&DAT_83c6acea)[uVar10 * 4],
                       *(short *)(uVar10 * 8 + -0x7c395304),*(short *)(uVar10 * 8 + -0x7c395302),
                       argument1,0);
        }
        (*h1_gui->api_8a0)(0,argument1);
      }
    } while ((*(int *)(native_locals+112)) != 0);
    (*h1_gui->api_89c)(argument1);
    if ((&DAT_83cc1080)[uVar8] != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar8 * 0xc));
      (&DAT_83cc1080)[uVar8] = '\0';
    }
    if ((&DAT_83cc1080)[uVar9] != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar9 * 0xc));
      (&DAT_83cc1080)[uVar9] = '\0';
    }
    audio_play_sample(4,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
    resource_release(0x2713);
    audio_play_sample(5,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
    resource_release(0x2714);
    audio_play_sample(6,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+80)));
    resource_release(0x2716);
  }
  return uVar2;
}
