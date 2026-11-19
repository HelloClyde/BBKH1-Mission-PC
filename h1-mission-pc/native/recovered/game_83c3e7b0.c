#include "recovered.h"

uint game_83c3e7b0(int param_1)

{
  _Alignas(16) byte native_locals[256];
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  ushort uVar10;
  int *piVar11;
  int iVar12;
  char *pcVar13;
  uint uVar14;
  short sVar15;
  uint uVar16;





















  uVar1 = (*h1_gui->api_898)();
  if (uVar1 == 0) {
    uVar1 = 0;
  }
  else {
    (*h1_gui->api_900)(0x15f9fc,uVar1);
    (*h1_gui->api_8fc)(0,uVar1);
    (*h1_gui->api_908)(0,uVar1);
    uVar2 = (*h1_gui->api_898)();
    if (uVar2 == 0) {
      uVar1 = (*h1_gui->api_89c)(uVar1);
    }
    else {
      uVar16 = 0;
      (*h1_gui->api_900)(0x15f9fc,uVar2);
      (*h1_gui->api_8fc)(0,uVar2);
      (*(uint *)(native_locals+168)) = 0xff;
      (*h1_gui->api_908)(0,uVar2);
      (*(uint *)(native_locals+180)) = 0xff;
      (*h1_gui->api_8a0)(uVar2,0);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
      game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+48)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+80)));
      game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+112)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+164)) = (uint)DAT_83c793a8;
      resource_draw_blended((*(uint *)(native_locals+164)),0,0,0x1e0,0x110,0,0,uVar2,0,0x28);
      game_83c37b40(99,'\x01',0x25);
      (*(uint *)(native_locals+148)) = (uint)DAT_83c793a8;
      resource_draw((*(uint *)(native_locals+148)),DAT_83c6ac48,DAT_83c6ac4a,DAT_83c6ac4c,DAT_83c6ac4e,0,0,uVar2,1);
      (*(int *)(native_locals+144)) = 1;
      (*(int *)(native_locals+184)) = 1;
      (*h1_gui->api_8a0)(uVar1,uVar2);
      game_83c37b40(99,'\x01',0xe);
      (*(uint *)(native_locals+152)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x26);
      (*(uint *)(native_locals+156)) = (uint)DAT_83c793a8;
      iVar12 = 0xf;
      game_83c37b40(99,'\x01',0xf);
      (*(uint *)(native_locals+160)) = (uint)DAT_83c793a8;
      uVar3 = game_83c42c30(param_1,'\x01',iVar12);
      (*(int *)(native_locals+172)) = 0;
      (*(uint *)(native_locals+176)) = (int)(uVar3 + 5) / 6 & 0xffff;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 2) {
          iVar12 = (int)(short)(*(undefined4 *)(native_locals+8));
          (*(uint *)(native_locals+168)) = 0xff;
          iVar9 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
          (*(int *)(native_locals+184)) = 1;
          (*(int *)(native_locals+172)) = 0;
          if (((((short)DAT_83c6ac48 + 0x12e < iVar12) && (iVar12 < (short)DAT_83c6ac48 + 0x14e)) &&
              ((short)DAT_83c6ac4a + 3 < iVar9)) && (iVar9 < (short)DAT_83c6ac4a + 0x18)) {
            (*(int *)(native_locals+0)) = 0x10;
            (*(int *)(native_locals+4)) = 1;
            (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
            audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
          }
          else {
            uVar4 = 5;
            iVar6 = 0x28;
            do {
              iVar7 = (int)(short)DAT_83c6ac48 + (int)*(short *)((int)&DAT_83c6ac98 + iVar6);
              if (((iVar7 < iVar12) && (iVar12 < iVar7 + *(short *)((int)&DAT_83c6ac9c + iVar6))) &&
                 ((iVar7 = (int)(short)DAT_83c6ac4a + (int)*(short *)((int)&DAT_83c6ac9a + iVar6),
                  iVar7 < iVar9 && (iVar9 < iVar7 + *(short *)((int)&DAT_83c6ac9e + iVar6)))))
              break;
              uVar4 = uVar4 + 1 & 0xff;
              iVar6 = uVar4 << 3;
            } while (uVar4 < 7);
            if (uVar4 == 5) {
              if (uVar16 == 0) goto LAB_83c3eb14;
              uVar16 = uVar16 - 6 & 0xffff;
            }
            else if (uVar4 == 6) {
              if ((int)((*(uint *)(native_locals+176)) - 3) <= (int)(uVar16 / 6)) goto LAB_83c3eb14;
              uVar16 = uVar16 + 6 & 0xffff;
            }
            if ((*(uint *)(native_locals+180)) != 0xff) {
              iVar6 = (uVar16 + (*(uint *)(native_locals+180))) * 4 + param_1;
              uVar4 = (uint)*(ushort *)(iVar6 + 0xba);
              if (((uVar4 != 0) && (pcVar13 = (char *)game_83c1dff4(uVar4), pcVar13 != (char *)0x0))
                 && (*pcVar13 != '\x04')) {
                uVar4 = (uint)(short)DAT_83c6ac48;
                uVar10 = *(ushort *)(iVar6 + 0xba);
                uVar14 = 0;
                iVar6 = 0;
                do {
                  iVar7 = uVar4 + (int)*(short *)((int)&DAT_83c6ac98 + iVar6);
                  if ((((iVar7 < iVar12) &&
                       (iVar12 < iVar7 + *(short *)((int)&DAT_83c6ac9c + iVar6))) &&
                      (iVar7 = (int)(short)DAT_83c6ac4a +
                               (int)*(short *)((int)&DAT_83c6ac9a + iVar6), iVar7 < iVar9)) &&
                     (iVar9 < iVar7 + *(short *)((int)&DAT_83c6ac9e + iVar6))) break;
                  uVar14 = uVar14 + 1 & 0xff;
                  iVar6 = uVar14 << 3;
                } while (uVar14 < 5);
                if (uVar14 < 3) {
                  uVar4 = (*(uint *)(native_locals+188));
                  game_83c3fc5c(param_1,'\x01',(*(uint *)(native_locals+188)),uVar10,(char)uVar14 + '\x01');
                }
                else if (uVar14 < 5) {
                  uVar4 = (*(uint *)(native_locals+188));
                  game_83c41298(param_1,'\x01',(*(uint *)(native_locals+188)),uVar10,(char)uVar14 + 0xfe);
                }
                uVar4 = game_83c42c30(param_1,'\x01',uVar4);
                (*(uint *)(native_locals+176)) = (int)(uVar4 + 5) / 6 & 0xffff;
                if (((uVar4 < uVar3) && (uVar4 % 6 == 0)) && (uVar16 != 0)) {
                  uVar16 = uVar16 - 6 & 0xffff;
                }
                goto LAB_83c3eaf8;
              }
            }
          }
        }
        else {
          uVar4 = uVar3;
          if ((*(int *)(native_locals+0)) < 3) {
            iVar12 = (int)(short)(*(undefined4 *)(native_locals+8));
            if ((*(int *)(native_locals+0)) == 1) {
              iVar9 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
              uVar10 = DAT_83c6ac48;
              if ((short)DAT_83c6ac48 + 0xb < iVar12) {
                iVar6 = (uint)DAT_83c6ac48 << 0x10;
                if (iVar12 < (short)DAT_83c6ac48 + 0xd1) {
                  iVar6 = (uint)DAT_83c6ac48 << 0x10;
                  if (((short)DAT_83c6ac4a + 0x25 < iVar9) &&
                     (iVar6 = (uint)DAT_83c6ac48 << 0x10, iVar9 < (short)DAT_83c6ac4a + 0x88)) {
                    uVar3 = 0;
                    iVar6 = 0;
                    do {
                      iVar7 = (int)(short)uVar10 + (int)*(short *)((int)&DAT_83c6ac50 + iVar6);
                      if ((((iVar7 < iVar12) && (iVar12 < iVar7 + 0x20)) &&
                          (iVar6 = (int)(short)DAT_83c6ac4a +
                                   (int)*(short *)((int)&DAT_83c6ac52 + iVar6), iVar6 < iVar9)) &&
                         (iVar9 < iVar6 + 0x20)) {
                        iVar6 = (uVar16 + uVar3) * 4 + param_1;
                        if (*(short *)(iVar6 + 0xba) == 0) {
                          (*(uint *)(native_locals+180)) = 0xff;
                          (*(int *)(native_locals+184)) = 1;
                        }
                        else {
                          audio_play_sample(7,(*(int (*)[8])(native_locals+112)),1,1);
                          (*(int *)(native_locals+184)) = 1;
                          (*(uint *)(native_locals+180)) = uVar3;
                          (*(uint *)(native_locals+188)) = game_83c1dff4((uint)*(ushort *)(iVar6 + 0xba));
                          (*(int *)(native_locals+172)) = 1;
                          uVar10 = DAT_83c6ac48;
                        }
                      }
                      uVar3 = uVar3 + 1 & 0xff;
                      iVar6 = uVar3 << 2;
                    } while (uVar3 < 0x12);
                    goto LAB_83c3f618;
                  }
                }
              }
              else {
LAB_83c3f618:
                iVar6 = (uint)uVar10 << 0x10;
              }
              (*(uint *)(native_locals+168)) = 0xff;
              uVar3 = 0;
              iVar7 = 0;
              do {
                iVar8 = (iVar6 >> 0x10) + (int)*(short *)((int)&DAT_83c6ac98 + iVar7);
                if (((iVar8 < iVar12) && (iVar12 < iVar8 + *(short *)((int)&DAT_83c6ac9c + iVar7)))
                   && ((iVar8 = (int)(short)DAT_83c6ac4a +
                                (int)*(short *)((int)&DAT_83c6ac9a + iVar7), iVar8 < iVar9 &&
                       (iVar9 < iVar8 + *(short *)((int)&DAT_83c6ac9e + iVar7))))) {
                  (*(int *)(native_locals+184)) = 1;
                  (*(uint *)(native_locals+168)) = uVar3;
                  if (uVar3 < 5) {
                    uVar3 = 5;
                    piVar11 = (*(int (*)[8])(native_locals+48));
                  }
                  else {
                    uVar3 = 6;
                    piVar11 = (*(int (*)[8])(native_locals+80));
                  }
                  goto LAB_83c3f6e0;
                }
                uVar3 = uVar3 + 1 & 0xff;
                iVar7 = uVar3 << 3;
              } while (uVar3 < 7);
              if ((*(int *)(native_locals+184)) == 0) {
                (*(uint *)(native_locals+180)) = 0xff;
                (*(uint *)(native_locals+168)) = 0xff;
              }
            }
          }
          else if ((*(int *)(native_locals+0)) == 0x10) {
            uVar3 = 4;
            if ((*(int *)(native_locals+4)) == 1) {
              (*(int *)(native_locals+144)) = 0;
            }
            piVar11 = (*(int (*)[8])(native_locals+16));
LAB_83c3f6e0:
            audio_play_sample(uVar3,piVar11,1,1);
          }
LAB_83c3eaf8:
          game_83c15d58(&(*(int *)(native_locals+0)));
          uVar3 = uVar4;
          if ((*(int *)(native_locals+184)) == 1) {
            (*(int *)(native_locals+184)) = 0;
            (*h1_gui->api_8a0)(uVar2,uVar1);
            game_83c3fa90(param_1 + 0xb8,uVar4,uVar16,uVar2);
            if (3 < (*(uint *)(native_locals+176))) {
              if ((*(uint *)(native_locals+176)) - 3 == 0) {
                trap(7);
              }
              resource_draw((*(uint *)(native_locals+160)),DAT_83c6ac48 + 0xd2,
                           (short)(((uint)DAT_83c6ac4a +
                                    (int)((uVar16 / 6) * 0x38) / (int)((*(uint *)(native_locals+176)) - 3) + 0x37) *
                                   0x10000 >> 0x10),DAT_83c6ac28,DAT_83c6ac2a,DAT_83c6ac24,
                           DAT_83c6ac26,uVar2,0);
            }
            uVar4 = (*(uint *)(native_locals+168));
            if ((*(uint *)(native_locals+168)) != 0xff) {
              if ((*(uint *)(native_locals+168)) < 5) {
                resource_draw((*(uint *)(native_locals+156)),DAT_83c6ac48 + (&DAT_83c6ac98)[(*(uint *)(native_locals+168)) * 4],
                             DAT_83c6ac4a + (&DAT_83c6ac9a)[(*(uint *)(native_locals+168)) * 4],
                             (&DAT_83c6ac9c)[(*(uint *)(native_locals+168)) * 4],(&DAT_83c6ac9e)[(*(uint *)(native_locals+168)) * 4],
                             *(short *)((*(uint *)(native_locals+168)) * 4 + -0x7c395330),
                             *(short *)((*(uint *)(native_locals+168)) * 4 + -0x7c39532e),uVar2,0);
                if ((*(uint *)(native_locals+180)) != 0xff) {
                  switch(uVar4) {
                  case 0:
                    switch(*(undefined2 *)((*(uint *)(native_locals+188)) + 0x20)) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                      puVar5 = &DAT_83c6b1ec;
                      break;
                    case 7:
                      puVar5 = &DAT_83c6b264;
                      break;
                    case 8:
                      puVar5 = &DAT_83c6b2dc;
                      break;
                    case 9:
                      puVar5 = &DAT_83c6b354;
                      break;
                    default:
                      goto switchD_83c3ef80_default;
                    }
LAB_83c3efdc:
                    game_83c12f20(DAT_83c6ac48 + 0xf,DAT_83c6ac4a + 0x93,DAT_83c6ac48 + 0xdf,
                                 DAT_83c6ac4a + 0xd5,(int)puVar5,'\0',uVar2,'\0',1);
                    break;
                  case 1:
                    if (*(ushort *)((*(uint *)(native_locals+188)) + 0x2a) != 0) {
                      puVar5 = &DAT_83c6b354 + (uint)*(ushort *)((*(uint *)(native_locals+188)) + 0x2a) * 0x78;
                      goto LAB_83c3efdc;
                    }
                    break;
                  case 2:
                    if (*(ushort *)((*(uint *)(native_locals+188)) + 0x36) != 0) {
                      puVar5 = (undefined *)
                               ((uint)*(ushort *)((*(uint *)(native_locals+188)) + 0x36) * 0x78 + -0x7c394b44);
                      goto LAB_83c3efdc;
                    }
                    break;
                  case 3:
                    if (*(short *)((*(uint *)(native_locals+188)) + 0x20) != 0) {
                      puVar5 = &DAT_83c6b69c;
                      goto LAB_83c3efdc;
                    }
                    break;
                  case 4:
                    if (*(short *)((*(uint *)(native_locals+188)) + 0x2a) != 0) {
                      puVar5 = &DAT_83c6b728;
                      goto LAB_83c3efdc;
                    }
                  }
                }
              }
              else {
                iVar12 = (int)((*(uint *)(native_locals+168)) + 1) % 2;
                resource_draw((*(uint *)(native_locals+160)),DAT_83c6ac48 + (&DAT_83c6ac98)[(*(uint *)(native_locals+168)) * 4],
                             DAT_83c6ac4a + (&DAT_83c6ac9a)[(*(uint *)(native_locals+168)) * 4],
                             (&DAT_83c6ac10)[iVar12 * 8],(&DAT_83c6ac12)[iVar12 * 8],
                             (&DAT_83c6ac0c)[iVar12 * 8],(&DAT_83c6ac0e)[iVar12 * 8],uVar2,0);
              }
            }
switchD_83c3ef80_default:
            if (((*(uint *)(native_locals+180)) != 0xff) && (*(short *)((uVar16 + (*(uint *)(native_locals+180))) * 4 + param_1 + 0xba) != 0))
            {
              (*h1_gui->api_8e0)((int)(((uint)DAT_83c6ac48 +
                                        (uint)(ushort)(&DAT_83c6ac50)[(*(uint *)(native_locals+180)) * 2] + -1) * 0x10000
                                      ) >> 0x10,
                                 (int)(((uint)DAT_83c6ac4a +
                                        (uint)(ushort)(&DAT_83c6ac52)[(*(uint *)(native_locals+180)) * 2] + -1) * 0x10000
                                      ) >> 0x10,
                                 (int)(((uint)DAT_83c6ac48 +
                                        (uint)(ushort)(&DAT_83c6ac50)[(*(uint *)(native_locals+180)) * 2] + 0x20) *
                                      0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6ac4a +
                                        (uint)(ushort)(&DAT_83c6ac52)[(*(uint *)(native_locals+180)) * 2] + 0x20) *
                                      0x10000) >> 0x10,0xffffff,0,uVar2);
            }
            if ((*(int *)(native_locals+172)) != 0) {
              iVar12 = (uVar16 + (*(uint *)(native_locals+180))) * 4 + param_1;
              (*(int *)(native_locals+192)) = iVar12 + 0xb8;
              uVar4 = game_83c4bc34('\0',*(ushort *)(iVar12 + 0xba),0,0,0,0,0,'\0','\0','\0');
              iVar9 = (uint)DAT_83c6ac48 + (uint)(ushort)(&DAT_83c6ac50)[(*(uint *)(native_locals+180)) * 2];
              iVar12 = (iVar9 + 0x20) * 0x10000;
              sVar15 = (short)((uint)iVar12 >> 0x10);
              if (0x1e0 < (int)(short)DAT_83c6ac48 + (int)(short)(&DAT_83c6ac50)[(*(uint *)(native_locals+180)) * 2] +
                          0x11a) {
                sVar15 = (short)((uint)((((iVar12 >> 0x10) - iVar9) + 0xc6) * 0x10000) >> 0x10);
              }
              iVar12 = (int)((uVar4 * 0xd + 0x14) * 0x10000) >> 0x10;
              if (iVar12 < 0x78) {
                iVar12 = 0x78;
              }
              iVar9 = (int)(((uint)DAT_83c6ac4a + (uint)(ushort)(&DAT_83c6ac52)[(*(uint *)(native_locals+180)) * 2]) *
                           0x10000) >> 0x10;
              if (0x110 < iVar9 + iVar12) {
                iVar9 = ((iVar9 - (iVar9 + iVar12)) + 0x110) * 0x10000 >> 0x10;
              }
              resource_draw_blended((*(uint *)(native_locals+152)),sVar15,(short)iVar9,0xfa,(short)iVar12,0,0,uVar2,0,0x50);
              game_83c48244(sVar15,(short)iVar9,0xfa,(short)iVar12,*(short *)((*(int *)(native_locals+192)) + 2),uVar2,
                           '\x02',(uchar)uVar4,0,'\0');
            }
            (*h1_gui->api_8a0)(0,uVar2);
          }
        }
LAB_83c3eb14:
      } while ((*(int *)(native_locals+144)) != 0);
      pcVar13 = &DAT_83cc1080 + (*(uint *)(native_locals+148));
      (*h1_gui->api_89c)(uVar1);
      (*h1_gui->api_89c)(uVar2);
      if (*pcVar13 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+148)) * 0xc));
        *pcVar13 = '\0';
      }
      pcVar13 = &DAT_83cc1080 + (*(uint *)(native_locals+164));
      if (*pcVar13 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+164)) * 0xc));
        *pcVar13 = '\0';
      }
      pcVar13 = &DAT_83cc1080 + (*(uint *)(native_locals+152));
      if (*pcVar13 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+152)) * 0xc));
        *pcVar13 = '\0';
      }
      pcVar13 = &DAT_83cc1080 + (*(uint *)(native_locals+156));
      if (*pcVar13 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+156)) * 0xc));
        *pcVar13 = '\0';
      }
      pcVar13 = &DAT_83cc1080 + (*(uint *)(native_locals+160));
      if (*pcVar13 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+160)) * 0xc));
        *pcVar13 = '\0';
      }
      uVar1 = 0;
      if (uVar3 != 0) {
        iVar12 = 0;
        do {
          uVar2 = (uint)*(ushort *)(iVar12 + param_1 + 0xba);
          if (((uVar2 != 0) && (uVar2 = game_83c1dff4(uVar2), uVar2 != 0)) &&
             ((&DAT_83cc1080)[*(ushort *)(uVar2 + 0x12)] != '\0')) {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar2 + 0x12) * 0xc));
            (&DAT_83cc1080)[*(ushort *)(uVar2 + 0x12)] = 0;
          }
          uVar1 = uVar1 + 1 & 0xff;
          iVar12 = uVar1 << 2;
        } while (uVar1 < uVar3);
        uVar1 = 0;
        iVar12 = 0;
        do {
          game_83c1e104((uint)*(ushort *)(iVar12 + param_1 + 0xba));
          uVar1 = uVar1 + 1 & 0xff;
          iVar12 = uVar1 << 2;
        } while (uVar1 < uVar3);
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
      resource_release(0x2715);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
      resource_release(0x2714);
      audio_play_sample(6,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+80)));
      resource_release(0x2717);
      audio_play_sample(7,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+112)));
      uVar1 = resource_release(0x2716);
    }
  }
  return uVar1;
}
