#include "recovered.h"

uint game_83c42d24(int param_1)

{
  _Alignas(16) byte native_locals[288];
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  ushort *puVar5;
  int iVar6;
  ushort uVar7;
  int iVar8;
  undefined *puVar9;
  short sVar10;
  int *piVar11;
  short sVar12;
  short sVar13;
  uint uVar14;
  short *argument2;
  short sVar15;
  char *pcVar16;
  int iVar17;
  short *unaff_s7;
  short sVar18;
  short sVar19;
  uint uVar20;





























  uVar2 = (*h1_gui->api_898)();
  if (uVar2 == 0) {
    uVar2 = 0;
  }
  else {
    (*h1_gui->api_900)(0x15f9fc,uVar2);
    (*h1_gui->api_8fc)(0,uVar2);
    (*h1_gui->api_908)(0,uVar2);
    uVar3 = (*h1_gui->api_898)();
    if (uVar3 == 0) {
      uVar2 = (*h1_gui->api_89c)(uVar2);
    }
    else {
      (*h1_gui->api_900)(0x15f9fc,uVar3);
      (*h1_gui->api_8fc)(0,uVar3);
      (*h1_gui->api_908)(0,uVar3);
      (*h1_gui->api_8a0)(uVar3,0);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
      game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+48)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+80)));
      game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+112)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+164)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',9);
      (*(uint *)(native_locals+168)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x3f);
      (*(uint *)(native_locals+176)) = (uint)DAT_83c793a8;
      if (*(char *)(param_1 + 0x34) == '\0') {
        uVar14 = 0xd;
      }
      else {
        uVar14 = 0x13;
      }
      game_83c37b40(99,'\x01',uVar14);
      (*(uint *)(native_locals+148)) = (uint)DAT_83c793a8;
      (*(int *)(native_locals+184)) = 0xff;
      (*h1_gui->api_8a0)(uVar2,uVar3);
      game_83c37b40(99,'\x01',0xe);
      (*(uint *)(native_locals+152)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x1d);
      (*(uint *)(native_locals+156)) = (uint)DAT_83c793a8;
      argument2 = (short *)0xf;
      game_83c37b40(99,'\x01',0xf);
      (*(uint *)(native_locals+160)) = (uint)DAT_83c793a8;
      uVar14 = game_83c42c30(param_1,'\x01',(int)argument2);
      (*(undefined4 *)(native_locals+180)) = 0xff;
      (*(short * *)(native_locals+208)) = (short *)0x0;
      (*(uint *)(native_locals+212)) = 0;
      (*(int *)(native_locals+192)) = 0;
      (*(uint *)(native_locals+196)) = 0xff;
      (*(int *)(native_locals+144)) = 1;
      (*(int *)(native_locals+216)) = 1;
      (*(int *)(native_locals+188)) = 0;
      (*(uint *)(native_locals+204)) = (int)(uVar14 + 2) / 3 & 0xffff;
      (*(uint *)(native_locals+200)) = uVar14;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 2) {
          iVar17 = (int)(short)(*(undefined4 *)(native_locals+8));
          iVar8 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
          (*(undefined4 *)(native_locals+180)) = 0xff;
          (*(int *)(native_locals+216)) = 1;
          (*(int *)(native_locals+188)) = 0;
          if (((((short)DAT_83c6aa38 + 0x70 < iVar17) && (iVar17 < (short)DAT_83c6aa38 + 0x7e)) &&
              ((short)DAT_83c6aa3a + 0x26 < iVar8)) && (iVar8 < (short)DAT_83c6aa3a + 0x35)) {
            if ((*(short * *)(native_locals+208)) != (short *)0x0) {
              (*(short * *)(native_locals+208)) = (short *)((uint)((int)(*(short * *)(native_locals+208)) + -3) & 0xffff);
LAB_83c445c0:
              (*(int *)(native_locals+216)) = 1;
LAB_83c445c8:
              if ((*(int *)(native_locals+184)) == 1) {
                iVar6 = (int)((int)(*(short * *)(native_locals+208)) + (*(uint *)(native_locals+212))) * 4 + param_1;
                uVar4 = (uint)*(ushort *)(iVar6 + 0xba);
                if (((uVar4 != 0) &&
                    (unaff_s7 = (short *)game_83c1dff4(uVar4), unaff_s7 != (short *)0x0)) &&
                   ((char)*unaff_s7 != '\x04')) {
                  uVar7 = *(ushort *)(iVar6 + 0xba);
LAB_83c449ec:
                  (*(uint *)(native_locals+172)) = (uint)uVar7;
                  (*(uint *)(native_locals+200)) = uVar14;
                  goto LAB_83c445dc;
                }
              }
              else {
                if ((*(int *)(native_locals+184)) != 2) {
LAB_83c445dc:
                  if ((((short)DAT_83c6aa38 + 0x86 < iVar17) &&
                      (iVar17 < (short)DAT_83c6aa38 + 0xb4)) &&
                     (((short)DAT_83c6aa3a + 0x25 < iVar8 && (iVar8 < (short)DAT_83c6aa3a + 0x45))))
                  {
                    if ((*(int *)(native_locals+184)) == 1) {
                      argument2 = (short *)0x1;
                      uVar14 = game_83c48e64(param_1,*(short *)((int)((int)(*(short * *)(native_locals+208)) + (*(uint *)(native_locals+212))) *
                                                               4 + param_1 + 0xba),'\x01');
                      uVar7 = (ushort)(*(uint *)(native_locals+172));
joined_r0x83c44778:
                      if (uVar14 != 0) {
                        argument2 = (short *)0x0;
                        game_83c3c4e0(uVar7,(int)unaff_s7,0,&DAT_83c793c6);
                      }
                    }
                  }
                  else if (((((short)DAT_83c6aa38 + 0x80 < iVar17) &&
                            (iVar17 < (short)DAT_83c6aa38 + 0xb4)) &&
                           ((short)DAT_83c6aa3a + 0x47 < iVar8)) &&
                          (iVar8 < (short)DAT_83c6aa3a + 0x67)) {
                    if ((*(int *)(native_locals+184)) == 2) {
                      uVar14 = game_83c4b3dc(param_1,*(short *)((*(uint *)(native_locals+212)) * 2 + param_1 + 8));
                      uVar7 = (ushort)(*(uint *)(native_locals+172));
                      goto joined_r0x83c44778;
                    }
                  }
                  else if ((((short)DAT_83c6aa38 + 0x80 < iVar17) &&
                           (iVar17 < (short)DAT_83c6aa38 + 0xb4)) &&
                          (((short)DAT_83c6aa3a + 0x6b < iVar8 &&
                           (iVar8 < (short)DAT_83c6aa3a + 0x86)))) {
                    if ((*(int *)(native_locals+184)) == 1) {
                      iVar17 = (int)((int)(*(short * *)(native_locals+208)) + (*(uint *)(native_locals+212))) * 4 + param_1;
                      unaff_s7 = (short *)game_83c1dff4((uint)*(ushort *)(iVar17 + 0xba));
                      if ((unaff_s7 == (short *)0x0) || ((char)*unaff_s7 == '\x04'))
                      goto LAB_83c4306c;
                      argument2 = (short *)0x1;
                      game_83c4ac74(param_1,*(short *)(iVar17 + 0xba),1,1);
                    }
                    else {
                      argument2 = (short *)0x0;
                      if ((*(int *)(native_locals+184)) == 2) {
                        game_83c013b0(param_1,*(char *)((int)unaff_s7 + 1) + 0xff,'\0');
                        *(undefined2 *)((uint)*(byte *)((int)unaff_s7 + 1) * 2 + param_1 + 6) = 0;
                      }
                    }
                    if ((*(int *)(native_locals+184)) - 1U < 2) {
                      if ((&DAT_83cc1080)[(ushort)unaff_s7[9]] != '\0') {
                        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)(ushort)unaff_s7[9] * 0xc));
                        (&DAT_83cc1080)[(ushort)unaff_s7[9]] = 0;
                      }
                      game_83c1e104((*(uint *)(native_locals+172)));
                    }
                  }
                  else if ((((short)DAT_83c6aa38 + 0x80 < iVar17) &&
                           (iVar17 < (short)DAT_83c6aa38 + 0xb4)) &&
                          (((short)DAT_83c6aa3a + 0xc2 < iVar8 &&
                           (iVar8 < (short)DAT_83c6aa3a + 0xdc)))) {
                    if ((*(int *)(native_locals+184)) == 1) {
                      puVar9 = &DAT_83c6c464;
                      if ((char)*unaff_s7 != '\x05') {
                        argument2 = unaff_s7;
                        game_83c21c88(param_1,*(ushort *)
                                              ((int)((int)(*(short * *)(native_locals+208)) + (*(uint *)(native_locals+212))) * 4 + param_1 +
                                              0xba),(int)unaff_s7);
                        goto LAB_83c44640;
                      }
                    }
                    else if ((*(int *)(native_locals+184)) == 2) {
                      puVar9 = &DAT_83c6c44c;
                    }
                    else {
                      puVar9 = &DAT_83c6c430;
                    }
                    argument2 = (short *)0x0;
                    game_83c13910((uint)puVar9,100,0);
                    goto LAB_83c4306c;
                  }
LAB_83c44640:
                  uVar14 = game_83c42c30(param_1,'\x01',(int)argument2);
                  bVar1 = uVar14 < (*(uint *)(native_locals+200));
                  (*(uint *)(native_locals+204)) = (int)(uVar14 + 2) / 3 & 0xffff;
                  (*(uint *)(native_locals+200)) = uVar14;
                  if (((bVar1) && (uVar14 % 3 == 0)) && ((*(short * *)(native_locals+208)) != (short *)0x0)) {
                    (*(short * *)(native_locals+208)) = (short *)((uint)((int)(*(short * *)(native_locals+208)) + -3) & 0xffff);
                  }
                  goto LAB_83c43050;
                }
                iVar6 = (*(uint *)(native_locals+212)) * 2 + param_1;
                uVar4 = (uint)*(ushort *)(iVar6 + 8);
                if (((uVar4 != 0) &&
                    (unaff_s7 = (short *)game_83c1dff4(uVar4), unaff_s7 != (short *)0x0)) &&
                   ((char)*unaff_s7 != '\x04')) {
                  uVar7 = *(ushort *)(iVar6 + 8);
                  goto LAB_83c449ec;
                }
              }
            }
          }
          else if ((((short)DAT_83c6aa38 + 0x70 < iVar17) && (iVar17 < (short)DAT_83c6aa38 + 0x7e))
                  && (((short)DAT_83c6aa3a + 0xba < iVar8 && (iVar8 < (short)DAT_83c6aa3a + 0xc9))))
          {
            if ((int)((uint)(*(short * *)(native_locals+208)) / 3 & 0xffff) < (int)((*(uint *)(native_locals+204)) - 5)) {
              (*(short * *)(native_locals+208)) = (short *)((uint)((int)(*(short * *)(native_locals+208)) + 3) & 0xffff);
              goto LAB_83c445c0;
            }
          }
          else {
            if (((iVar17 <= (short)DAT_83c6aa38 + 0x12e) || ((short)DAT_83c6aa38 + 0x14e <= iVar17))
               || ((iVar8 <= (short)DAT_83c6aa3a + 3 || ((short)DAT_83c6aa3a + 0x18 <= iVar8)))) {
              if (((iVar17 - 1U < 0x1df) && (0xfe < iVar8)) && (iVar8 < 0x110)) {
                uVar4 = 1;
                iVar6 = 4;
                do {
                  if (((*(short *)(iVar6 + -0x7c39552c) < iVar17) &&
                      (iVar17 < *(short *)(iVar6 + -0x7c39552c) + 0x1a)) &&
                     ((*(short *)(iVar6 + -0x7c39552a) < iVar8 &&
                      (iVar8 < *(short *)(iVar6 + -0x7c39552a) + 0x12)))) break;
                  uVar4 = uVar4 + 1 & 0xff;
                  iVar6 = uVar4 << 2;
                } while (uVar4 < 8);
                if (uVar4 - 1 < 7) {
                  if ((uVar4 == 1) && ((*(int *)(native_locals+192)) == 0)) {
                    (*(int *)(native_locals+192)) = 1;
                    goto LAB_83c4306c;
                  }
                  (*(int *)(native_locals+0)) = 0x10;
                  (*(uint *)(native_locals+4)) = 1;
                  (*h1_gui->api_858)(0x10,1,(uint)(*(undefined4 *)(native_locals+8)));
                  argument2 = (short *)0x1;
                  (*(uint *)(native_locals+196)) = uVar4;
                  audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
                }
              }
              else {
                if (iVar17 <= (short)DAT_83c6aa38 + 0x80) goto LAB_83c445c0;
                if (((iVar17 < (short)DAT_83c6aa38 + 0xb4) && ((short)DAT_83c6aa3a + 0xa0 < iVar8))
                   && (iVar8 < (short)DAT_83c6aa3a + 0xba)) {
                  game_83c21b34(param_1);
                }
              }
              goto LAB_83c445c8;
            }
            (*(int *)(native_locals+0)) = 0x10;
            (*(uint *)(native_locals+4)) = 1;
            (*h1_gui->api_858)(0x10,1,(uint)(*(undefined4 *)(native_locals+8)));
            argument2 = (short *)0x1;
            audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
          }
          goto LAB_83c4306c;
        }
        if ((*(int *)(native_locals+0)) < 3) {
          iVar17 = (int)(short)(*(undefined4 *)(native_locals+8));
          if ((*(int *)(native_locals+0)) == 1) {
            iVar8 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
            if ((((short)DAT_83c6aa38 + 0xd < iVar17) && (iVar17 < (short)DAT_83c6aa38 + 0x6e)) &&
               (((short)DAT_83c6aa3a + 0x27 < iVar8 &&
                (uVar4 = 0, iVar8 < (short)DAT_83c6aa3a + 0xca)))) {
              iVar6 = 0;
              do {
                argument2 = (short *)((int)&DAT_83c6aa40 + iVar6);
                if ((((int)(short)DAT_83c6aa38 + (int)*argument2 < iVar17) &&
                    (iVar17 < (int)(short)DAT_83c6aa38 + (int)*argument2 + 0x20)) &&
                   ((iVar6 = (int)(short)DAT_83c6aa3a + (int)*(short *)((int)&DAT_83c6aa42 + iVar6),
                    iVar6 < iVar8 && (iVar8 < iVar6 + 0x20)))) {
                  if (*(short *)((int)((int)(*(short * *)(native_locals+208)) + uVar4) * 4 + param_1 + 0xba) == 0) {
                    (*(int *)(native_locals+184)) = 0xff;
                    (*(int *)(native_locals+216)) = 1;
                  }
                  else {
                    argument2 = (short *)0x1;
                    (*(int *)(native_locals+184)) = 1;
                    (*(int *)(native_locals+216)) = 1;
                    (*(int *)(native_locals+188)) = 1;
                    (*(uint *)(native_locals+212)) = uVar4;
                    audio_play_sample(7,(*(int (*)[8])(native_locals+112)),1,1);
                  }
                }
                uVar4 = uVar4 + 1 & 0xff;
                iVar6 = uVar4 << 2;
              } while (uVar4 < 0xf);
              goto LAB_83c44138;
            }
            if (((((short)DAT_83c6aa38 + 0x70 < iVar17) && (iVar17 < (short)DAT_83c6aa38 + 0x7e)) &&
                ((short)DAT_83c6aa3a + 0x26 < iVar8)) && (iVar8 < (short)DAT_83c6aa3a + 0x35)) {
              uVar4 = 6;
              piVar11 = (*(int (*)[8])(native_locals+80));
              (*(undefined4 *)(native_locals+180)) = 1;
LAB_83c443b0:
              argument2 = (short *)0x1;
              (*(int *)(native_locals+216)) = 1;
              audio_play_sample(uVar4,piVar11,1,1);
            }
            else {
              if ((((short)DAT_83c6aa38 + 0x70 < iVar17) && (iVar17 < (short)DAT_83c6aa38 + 0x7e))
                 && (((short)DAT_83c6aa3a + 0xba < iVar8 &&
                     (argument2 = (short *)0x1, iVar8 < (short)DAT_83c6aa3a + 0xc9)))) {
                uVar4 = 6;
                piVar11 = (*(int (*)[8])(native_locals+80));
                (*(undefined4 *)(native_locals+180)) = 2;
                goto LAB_83c443b0;
              }
              if ((((short)DAT_83c6aa38 + 0x86 < iVar17) && (iVar17 < (short)DAT_83c6aa38 + 0xb4))
                 && (((short)DAT_83c6aa3a + 0x25 < iVar8 && (iVar8 < (short)DAT_83c6aa3a + 0x45))))
              {
                (*(undefined4 *)(native_locals+180)) = 3;
                (*(int *)(native_locals+216)) = 1;
              }
              else {
                if ((((iVar17 <= (short)DAT_83c6aa38 + 0x80) ||
                     ((short)DAT_83c6aa38 + 0xb4 <= iVar17)) ||
                    (iVar8 <= (short)DAT_83c6aa3a + 0x47)) || ((short)DAT_83c6aa3a + 0x67 <= iVar8))
                {
                  if (((((short)DAT_83c6aa38 + 0x80 < iVar17) &&
                       (iVar17 < (short)DAT_83c6aa38 + 0xb4)) &&
                      ((short)DAT_83c6aa3a + 0x6b < iVar8)) &&
                     (argument2 = (short *)0x1, iVar8 < (short)DAT_83c6aa3a + 0x86)) {
                    uVar4 = 5;
                    piVar11 = (*(int (*)[8])(native_locals+48));
                    (*(undefined4 *)(native_locals+180)) = 5;
                  }
                  else if ((((short)DAT_83c6aa38 + 0x80 < iVar17) &&
                           (iVar17 < (short)DAT_83c6aa38 + 0xb4)) &&
                          (((short)DAT_83c6aa3a + 0xa0 < iVar8 &&
                           (iVar8 < (short)DAT_83c6aa3a + 0xba)))) {
                    uVar4 = 5;
                    piVar11 = (*(int (*)[8])(native_locals+48));
                    (*(undefined4 *)(native_locals+180)) = 6;
                  }
                  else {
                    if ((((iVar17 <= (short)DAT_83c6aa38 + 0x80) ||
                         ((short)DAT_83c6aa38 + 0xb4 <= iVar17)) ||
                        (iVar8 <= (short)DAT_83c6aa3a + 0xc2)) ||
                       (argument2 = (short *)0x1, (short)DAT_83c6aa3a + 0xdc <= iVar8)) {
                      if ((((short)DAT_83c6aa38 + 0xb5 < iVar17) &&
                          (iVar17 < (short)DAT_83c6aa38 + 0x147)) &&
                         (((short)DAT_83c6aa3a + 0x26 < iVar8 &&
                          (uVar4 = 0, iVar8 < (short)DAT_83c6aa3a + 0xdb)))) {
                        iVar6 = 0;
                        do {
                          argument2 = (short *)((int)&DAT_83c6aa84 + iVar6);
                          if ((((int)(short)DAT_83c6aa38 + (int)*argument2 < iVar17) &&
                              (iVar17 < (int)(short)DAT_83c6aa38 + (int)*argument2 + 0x20)) &&
                             ((iVar6 = (int)(short)DAT_83c6aa3a +
                                       (int)*(short *)((int)&DAT_83c6aa86 + iVar6), iVar6 < iVar8 &&
                              (iVar8 < iVar6 + 0x20)))) {
                            if (*(short *)(uVar4 * 2 + param_1 + 8) == 0) {
                              (*(int *)(native_locals+184)) = 0xff;
                              (*(int *)(native_locals+216)) = 1;
                            }
                            else {
                              argument2 = (short *)0x1;
                              (*(int *)(native_locals+184)) = 2;
                              (*(int *)(native_locals+216)) = 1;
                              (*(int *)(native_locals+188)) = 1;
                              (*(uint *)(native_locals+212)) = uVar4;
                              audio_play_sample(7,(*(int (*)[8])(native_locals+112)),1,1);
                            }
                          }
                          uVar4 = uVar4 + 1 & 0xff;
                          iVar6 = uVar4 << 2;
                        } while (uVar4 < 10);
                      }
                      goto LAB_83c44138;
                    }
                    uVar4 = 5;
                    piVar11 = (*(int (*)[8])(native_locals+48));
                    (*(undefined4 *)(native_locals+180)) = 7;
                  }
                  goto LAB_83c443b0;
                }
                (*(undefined4 *)(native_locals+180)) = 4;
                (*(int *)(native_locals+216)) = 1;
              }
            }
LAB_83c44138:
            if ((*(int *)(native_locals+216)) != 1) {
              (*(int *)(native_locals+184)) = 0xff;
              (*(undefined4 *)(native_locals+180)) = 0xff;
            }
          }
        }
        else if ((*(int *)(native_locals+0)) == 0x10) {
          if (DAT_83cc1034 == (*(uint *)(native_locals+4))) {
            (*(uint *)(native_locals+4)) = 1;
            argument2 = (*(undefined4 *)(native_locals+8));
            (*h1_gui->api_858)(0x10,1,(uint)(*(undefined4 *)(native_locals+8)));
            goto LAB_83c4306c;
          }
          if ((*(uint *)(native_locals+4)) == 1) {
            (*(int *)(native_locals+144)) = 0;
          }
        }
LAB_83c43050:
        game_83c15d58(&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+216)) != 1) goto LAB_83c4306c;
        (*(int *)(native_locals+216)) = 0;
        (*h1_gui->api_8a0)(uVar3,uVar2);
        resource_draw_blended((*(uint *)(native_locals+164)),0,0,0x1e0,0x110,0,0,uVar3,0,0x28);
        resource_draw((*(uint *)(native_locals+168)),DAT_83c6aad8,DAT_83c6aada,0x1a,0x12,DAT_83c6aaf8,DAT_83c6aafa,uVar3,1
                    );
        resource_draw((*(uint *)(native_locals+148)),DAT_83c6aa38,DAT_83c6aa3a,DAT_83c6aa3c,DAT_83c6aa3e,0,0,uVar3,1);
        resource_draw((*(uint *)(native_locals+176)),DAT_83c6aa38 + DAT_83c6b07c,DAT_83c6aa3a + DAT_83c6b07e,DAT_83c6b080,
                     DAT_83c6b082,DAT_83c6b08c,DAT_83c6b08e,uVar3,1);
        resource_draw((*(uint *)(native_locals+176)),DAT_83c6aa38 + DAT_83c6b084,DAT_83c6aa3a + DAT_83c6b086,DAT_83c6b088,
                     DAT_83c6b08a,DAT_83c6b094,DAT_83c6b096,uVar3,1);
        argument2 = (*(short * *)(native_locals+208));
        game_83c4852c(param_1 + 0xb8,uVar14,(uint)(*(short * *)(native_locals+208)),uVar3);
        game_83c4b640(param_1,uVar3);
        if (5 < (*(uint *)(native_locals+204))) {
          if ((*(uint *)(native_locals+204)) - 5 == 0) {
            trap(7);
          }
          iVar17 = ((uint)DAT_83c6aa3a +
                    (int)(((uint)(*(short * *)(native_locals+208)) / 3 & 0xffff) * 0x7a) / (int)((*(uint *)(native_locals+204)) - 5) + 0x37) *
                   0x10000;
          argument2 = (short *)(iVar17 >> 0x10);
          resource_draw((*(uint *)(native_locals+160)),DAT_83c6aa38 + 0x70,(short)((uint)iVar17 >> 0x10),DAT_83c6ac28,
                       DAT_83c6ac2a,DAT_83c6ac24,DAT_83c6ac26,uVar3,0);
        }
        uVar4 = (*(uint *)(native_locals+156));
        switch((*(undefined4 *)(native_locals+180))) {
        default:
          goto switchD_83c438f8_caseD_0;
        case 1:
          sVar13 = DAT_83c6aa3a + 0x26;
          sVar18 = DAT_83c6ac12;
          sVar19 = DAT_83c6ac0c;
          sVar15 = DAT_83c6ac10;
          sVar12 = DAT_83c6ac0e;
          break;
        case 2:
          sVar13 = DAT_83c6aa3a + 0xba;
          sVar18 = DAT_83c6ac22;
          sVar19 = DAT_83c6ac1c;
          sVar15 = DAT_83c6ac20;
          sVar12 = DAT_83c6ac1e;
          break;
        case 3:
          sVar10 = DAT_83c6aa38 + 0x86;
          argument2 = (short *)((int)((DAT_83c6aa3a + 0x25) * 0x10000) >> 0x10);
          sVar15 = 0x2e;
          sVar18 = 0x20;
          sVar19 = 0;
          sVar12 = 0;
          goto LAB_83c43958;
        case 4:
          iVar17 = DAT_83c6aa3a + 0x47;
          sVar12 = 0x21;
          sVar18 = 0x20;
          goto LAB_83c43e2c;
        case 5:
          iVar17 = DAT_83c6aa3a + 0x6b;
          sVar18 = 0x1b;
          sVar12 = 0x42;
LAB_83c43e2c:
          sVar10 = DAT_83c6aa38 + 0x80;
          sVar15 = 0x34;
          argument2 = (short *)(iVar17 * 0x10000 >> 0x10);
          sVar19 = 0;
          goto LAB_83c43958;
        case 6:
          sVar15 = DAT_83c6b080;
          sVar18 = DAT_83c6b082;
          sVar19 = DAT_83c6b090;
          sVar12 = DAT_83c6b092;
          sVar13 = DAT_83c6b07e;
          sVar10 = DAT_83c6b07c;
          goto LAB_83c43ec4;
        case 7:
          sVar15 = DAT_83c6b088;
          sVar18 = DAT_83c6b08a;
          sVar19 = DAT_83c6b098;
          sVar12 = DAT_83c6b09a;
          sVar13 = DAT_83c6b086;
          sVar10 = DAT_83c6b084;
LAB_83c43ec4:
          sVar10 = DAT_83c6aa38 + sVar10;
          argument2 = (short *)(int)(short)(DAT_83c6aa3a + sVar13);
          uVar20 = 1;
          uVar4 = (*(uint *)(native_locals+176));
          goto LAB_83c43960;
        }
        sVar10 = DAT_83c6aa38 + 0x70;
        argument2 = (short *)(int)sVar13;
        uVar4 = (*(uint *)(native_locals+160));
LAB_83c43958:
        uVar20 = 0;
LAB_83c43960:
        resource_draw(uVar4,sVar10,(short)argument2,sVar15,sVar18,sVar19,sVar12,uVar3,uVar20);
switchD_83c438f8_caseD_0:
        if ((*(int *)(native_locals+184)) == 1) {
          if (*(short *)((int)((int)(*(short * *)(native_locals+208)) + (*(uint *)(native_locals+212))) * 4 + param_1 + 0xba) != 0) {
            puVar5 = &DAT_83c6aa40 + (*(uint *)(native_locals+212)) * 2;
            uVar7 = *puVar5;
            goto LAB_83c43cc0;
          }
        }
        else if (((*(int *)(native_locals+184)) == 2) && (*(short *)((*(uint *)(native_locals+212)) * 2 + param_1 + 8) != 0)) {
          puVar5 = &DAT_83c6aa84 + (*(uint *)(native_locals+212)) * 2;
          uVar7 = *puVar5;
LAB_83c43cc0:
          argument2 = (short *)((int)(((uint)DAT_83c6aa38 + (uint)uVar7 + 0x20) * 0x10000) >> 0x10);
          (*h1_gui->api_8e0)((int)(((uint)DAT_83c6aa38 + (uint)uVar7 + -1) * 0x10000) >> 0x10,
                             (int)(((uint)DAT_83c6aa3a + (uint)puVar5[1] + -1) * 0x10000) >> 0x10,
                             (uint)argument2,
                             (int)(((uint)DAT_83c6aa3a + (uint)puVar5[1] + 0x20) * 0x10000) >> 0x10,
                             0xffffff,0,uVar3);
        }
        if ((*(int *)(native_locals+188)) != 0) {
          if ((*(int *)(native_locals+184)) == 1) {
            iVar17 = (int)((int)(*(short * *)(native_locals+208)) + (*(uint *)(native_locals+212))) * 4 + param_1;
            (*(int *)(native_locals+220)) = iVar17 + 0xb8;
            uVar4 = game_83c4bc34('\0',*(ushort *)(iVar17 + 0xba),0,0,0,0,0,'\0','\0','\0');
            iVar8 = (uint)DAT_83c6aa38 + (uint)(ushort)(&DAT_83c6aa40)[(*(uint *)(native_locals+212)) * 2];
            iVar17 = (iVar8 + 0x20) * 0x10000;
            sVar15 = (short)((uint)iVar17 >> 0x10);
            if (0x1e0 < (int)(short)DAT_83c6aa38 + (int)(short)(&DAT_83c6aa40)[(*(uint *)(native_locals+212)) * 2] +
                        0x11a) {
              sVar15 = (short)((uint)((((iVar17 >> 0x10) - iVar8) + 0xc6) * 0x10000) >> 0x10);
            }
            iVar17 = (int)((uVar4 * 0xd + 0x14) * 0x10000) >> 0x10;
            if (iVar17 < 0x78) {
              iVar17 = 0x78;
            }
            iVar8 = (int)(((uint)DAT_83c6aa3a + (uint)(ushort)(&DAT_83c6aa42)[(*(uint *)(native_locals+212)) * 2]) *
                         0x10000) >> 0x10;
            if (0x110 < iVar8 + iVar17) {
              iVar8 = ((iVar8 - (iVar8 + iVar17)) + 0x110) * 0x10000 >> 0x10;
            }
            sVar12 = (short)iVar8;
            resource_draw_blended((*(uint *)(native_locals+152)),sVar15,sVar12,0xfa,(short)iVar17,0,0,uVar3,0,0x50);
            sVar19 = *(short *)((*(int *)(native_locals+220)) + 2);
            iVar8 = 2;
          }
          else {
            if ((*(int *)(native_locals+184)) != 2) goto LAB_83c439a8;
            (*(int *)(native_locals+224)) = (*(uint *)(native_locals+212)) * 2 + param_1;
            uVar4 = game_83c4bc34('\0',*(ushort *)((*(int *)(native_locals+224)) + 8),0,0,0,0,0,'\0','\0','\0');
            iVar8 = (uint)DAT_83c6aa38 + (uint)(ushort)(&DAT_83c6aa84)[(*(uint *)(native_locals+212)) * 2];
            iVar17 = (iVar8 + 0x20) * 0x10000;
            sVar15 = (short)((uint)iVar17 >> 0x10);
            if (0x1e0 < (int)(short)DAT_83c6aa38 + (int)(short)(&DAT_83c6aa84)[(*(uint *)(native_locals+212)) * 2] +
                        0x11a) {
              sVar15 = (short)((uint)((((iVar17 >> 0x10) - iVar8) + 0xc6) * 0x10000) >> 0x10);
            }
            iVar17 = (int)((uVar4 * 0xd + 0x14) * 0x10000) >> 0x10;
            if (iVar17 < 0x78) {
              iVar17 = 0x78;
            }
            iVar8 = (int)(((uint)DAT_83c6aa3a + (uint)(ushort)(&DAT_83c6aa86)[(*(uint *)(native_locals+212)) * 2]) *
                         0x10000) >> 0x10;
            if (0x110 < iVar8 + iVar17) {
              iVar8 = ((iVar8 - (iVar8 + iVar17)) + 0x110) * 0x10000 >> 0x10;
            }
            sVar12 = (short)iVar8;
            resource_draw_blended((*(uint *)(native_locals+152)),sVar15,sVar12,0xfa,(short)iVar17,0,0,uVar3,0,0x50);
            sVar19 = *(short *)((*(int *)(native_locals+224)) + 8);
            iVar8 = (*(int *)(native_locals+184));
          }
          argument2 = (short *)0xfa;
          game_83c48244(sVar15,sVar12,0xfa,(short)iVar17,sVar19,uVar3,(uchar)iVar8,(uchar)uVar4,0,
                       '\0');
        }
LAB_83c439a8:
        (*h1_gui->api_8a0)(0,uVar3);
LAB_83c4306c:
      } while ((*(int *)(native_locals+144)) != 0);
      pcVar16 = &DAT_83cc1080 + (*(uint *)(native_locals+148));
      (*h1_gui->api_8a0)(0,uVar2);
      (*h1_gui->api_89c)(uVar2);
      (*h1_gui->api_89c)(uVar3);
      if (*pcVar16 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+148)) * 0xc));
        *pcVar16 = '\0';
      }
      pcVar16 = &DAT_83cc1080 + (*(uint *)(native_locals+164));
      if (*pcVar16 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+164)) * 0xc));
        *pcVar16 = '\0';
      }
      pcVar16 = &DAT_83cc1080 + (*(uint *)(native_locals+152));
      if (*pcVar16 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+152)) * 0xc));
        *pcVar16 = '\0';
      }
      pcVar16 = &DAT_83cc1080 + (*(uint *)(native_locals+156));
      if (*pcVar16 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+156)) * 0xc));
        *pcVar16 = '\0';
      }
      pcVar16 = &DAT_83cc1080 + (*(uint *)(native_locals+160));
      if (*pcVar16 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+160)) * 0xc));
        *pcVar16 = '\0';
      }
      pcVar16 = &DAT_83cc1080 + (*(uint *)(native_locals+168));
      if (*pcVar16 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+168)) * 0xc));
        *pcVar16 = '\0';
      }
      pcVar16 = &DAT_83cc1080 + (*(uint *)(native_locals+176));
      if (*pcVar16 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+176)) * 0xc));
        *pcVar16 = '\0';
      }
      uVar2 = 0;
      if (uVar14 != 0) {
        iVar17 = 0;
        do {
          uVar3 = (uint)*(ushort *)(iVar17 + param_1 + 0xba);
          if (((uVar3 != 0) && (uVar3 = game_83c1dff4(uVar3), uVar3 != 0)) &&
             ((&DAT_83cc1080)[*(ushort *)(uVar3 + 0x12)] != '\0')) {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar3 + 0x12) * 0xc));
            (&DAT_83cc1080)[*(ushort *)(uVar3 + 0x12)] = 0;
          }
          uVar2 = uVar2 + 1 & 0xff;
          iVar17 = uVar2 << 2;
        } while (uVar2 < uVar14);
      }
      uVar2 = 0;
      iVar17 = 0;
      do {
        uVar3 = (uint)*(ushort *)(iVar17 + param_1 + 8);
        if (((uVar3 != 0) && (uVar3 = game_83c1dff4(uVar3), uVar3 != 0)) &&
           ((&DAT_83cc1080)[*(ushort *)(uVar3 + 0x12)] != '\0')) {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar3 + 0x12) * 0xc));
          (&DAT_83cc1080)[*(ushort *)(uVar3 + 0x12)] = 0;
        }
        uVar2 = uVar2 + 1 & 0xff;
        iVar17 = uVar2 << 1;
      } while (uVar2 < 10);
      uVar2 = 0;
      if (uVar14 != 0) {
        iVar17 = 0;
        do {
          game_83c1e104((uint)*(ushort *)(iVar17 + param_1 + 0xba));
          uVar2 = uVar2 + 1 & 0xff;
          iVar17 = uVar2 << 2;
        } while (uVar2 < uVar14);
      }
      uVar2 = 0;
      do {
        game_83c1e104((uint)*(ushort *)(uVar2 * 2 + param_1 + 8));
        uVar2 = uVar2 + 1 & 0xff;
      } while (uVar2 < 10);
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
      uVar2 = resource_release(0x2716);
      if (((*(uint *)(native_locals+196)) - 2 & 0xff) < 6) {
        bVar1 = (*(uint *)(native_locals+196)) < 8;
        (*(int *)(native_locals+0)) = 0x10;
        switch((*(uint *)(native_locals+196))) {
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
        case 6:
          (*(uint *)(native_locals+4)) = 1;
          break;
        case 7:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc1044;
        }
        (*h1_gui->api_858)(0x10,(*(uint *)(native_locals+4)),(uint)(*(undefined4 *)(native_locals+8)));
        (*(int *)(native_locals+0)) = 2;
        if (bVar1) {
                    /* WARNING: Switch is manually overridden */
          switch((*(uint *)(native_locals+196))) {
          case 2:
            (*(undefined4 *)(native_locals+8)) = (short *)((DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x46);
            break;
          case 3:
            (*(undefined4 *)(native_locals+8)) = (short *)((DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 100);
            break;
          case 4:
            (*(undefined4 *)(native_locals+8)) = (short *)((DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x17c);
            break;
          case 5:
            (*(undefined4 *)(native_locals+8)) = (short *)((DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x19a);
            break;
          case 6:
            (*(undefined4 *)(native_locals+8)) = (short *)((DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x1b6);
            break;
          case 7:
            (*(undefined4 *)(native_locals+8)) = (short *)((DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x1d1);
          }
        }
        uVar2 = (*h1_gui->api_858)(2,(*(uint *)(native_locals+4)),(uint)(*(undefined4 *)(native_locals+8)));
      }
    }
  }
  return uVar2;
}
