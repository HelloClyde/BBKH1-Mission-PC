#include "recovered.h"

/* WARNING: Type propagation algorithm not settling */

uint game_83c35ccc(short param_1,uint param_2,char *param_3,int param_4)

{
  _Alignas(16) byte native_locals[128];
  uchar uVar1;
  uint uVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  uchar *argument0;
  uint uVar6;
  int iVar7;
  undefined3 extraout_var;
  uchar *puVar8;
  H1GuiApi_910 *pHVar9;
  short sVar10;
  short sVar11;
  H1GuiApi_900 *pHVar12;
  undefined *argument2;
  uchar *puVar13;
  uint uVar14;
  char *pcVar15;
  uint *puVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;














  uVar2 = (uint)(ushort)param_1;
  uVar17 = param_2 & 0xff;
  uVar14 = 0;
  iVar5 = 0;
  while (*(ushort *)((int)&DAT_83cc56a0 + iVar5) != uVar2) {
    uVar14 = uVar14 + 1 & 0xff;
    iVar5 = uVar14 << 4;
    if (0x27 < uVar14) {
      return 0;
    }
  }
  if (0x27 < uVar14) {
    return 0;
  }
  argument0 = (uchar *)(*h1_gui->api_860)(0x14);
  if (argument0 == (uchar *)0x0) {
    return 0;
  }
  uVar6 = game_83c1d918(uVar2);
  if (uVar6 == 0) {
    (*h1_gui->api_864)((uint)argument0);
    return 0;
  }
  (*(int *)(native_locals+64)) = uVar14 * 0x10;
  (&DAT_83cc56a8)[uVar14 * 4] = (char *)(uVar6 + 0xd);
  iVar7 = game_83c50d94((char *)(uVar6 + 0xd));
  iVar5 = (*(int *)(native_locals+64));
  pHVar12 = h1_gui->api_900;
  *(uint *)((int)&DAT_83cc56ac + (*(int *)(native_locals+64))) = uVar6 + (iVar7 + 0xeU & 0xffff);
  (*pHVar12)(0,0);
  uVar14 = 0;
  (*h1_gui->api_8fc)(0xffffff,0);
  game_83c37b40(99,'\x01',0x2b);
  (*(uint *)(native_locals+48)) = (uint)DAT_83c793a8;
  resource_draw((*(uint *)(native_locals+48)),DAT_83c6aed4,DAT_83c6aed6,DAT_83c6aed8,DAT_83c6aeda,0,0,0,1);
  (*h1_gui->api_910)((int)((DAT_83c6aed4 + 0x40) * 0x10000) >> 0x10,
                     (int)((DAT_83c6aed6 + 0x90) * 0x10000) >> 0x10,0x83c6bf50,0);
  (*h1_gui->api_910)((int)((DAT_83c6aed4 + 0x98) * 0x10000) >> 0x10,
                     (int)((DAT_83c6aed6 + 0x90) * 0x10000) >> 0x10,0x83c6bf58,0);
  cVar4 = game_83c12e04(DAT_83c6aed4 + 0x10,(int)((DAT_83c6aed6 + 0xc) * 0x10000) >> 0x10,
                       DAT_83c6aed4 + DAT_83c6aed8 + -0x10,
                       (int)((DAT_83c6aed6 + 0x4e) * 0x10000) >> 0x10,
                       *(int *)((int)&DAT_83cc56ac + iVar5),'\0');
  (*(int *)(native_locals+40)) = CONCAT31(extraout_var,cVar4);
  uVar1 = *param_3;
  uVar6 = 0;
  (*(uint *)(native_locals+36)) = 0;
  uVar19 = 0;
  (*(uint *)(native_locals+32)) = 0;
  (*(uint *)(native_locals+44)) = 0;
  uVar18 = 0;
  (*(int *)(native_locals+52)) = 1;
  (*(int *)(native_locals+56)) = 1;
  (*(int *)(native_locals+60)) = 0;
  puVar8 = (uchar *)param_3;
  while (uVar1 != '\0') {
    puVar13 = argument0 + uVar6;
    if (*puVar8 == ':') {
      *puVar13 = ':';
      argument0[uVar6 + 1 & 0xff] = '\0';
      iVar5 = game_83c50d94((char *)argument0);
      (*(byte (*)[8])(native_locals+0))[uVar19] = (byte)iVar5;
      (*(byte (*)[8])(native_locals+8))[uVar19] = 0;
      (*h1_gui->api_910)((int)((DAT_83c6aed4 + 0xc) * 0x10000) >> 0x10,
                         (int)(((uint)DAT_83c6aed6 + uVar19 * 0xe + 0x54) * 0x10000) >> 0x10,
                         (uint)argument0,0);
      game_83c510ac(argument0,'\0',0x14);
      uVar19 = uVar19 + 1 & 0xff;
      uVar6 = 0;
      if (uVar17 <= uVar19) break;
    }
    else {
      uVar6 = uVar6 + 1 & 0xff;
      *puVar13 = *puVar8;
    }
    uVar14 = uVar14 + 1 & 0xff;
    puVar8 = (uchar *)(param_3 + uVar14);
    uVar1 = *puVar8;
  }
  bVar3 = true;
  do {
    (*h1_gui->api_854)((uint)&(*(int *)(native_locals+16)));
    uVar14 = uVar18;
    if ((*(int *)(native_locals+16)) == 0x10) {
      if ((*(int *)(native_locals+20)) != 0x68) {
        if ((*(int *)(native_locals+20)) < 0x69) {
          if ((*(int *)(native_locals+20)) == 0x1c) {
            if (uVar18 < uVar17) {
              puVar16 = (uint *)(uVar18 * 4 + param_4);
              (*h1_gui->api_9e8)(0x83c6bf60,*puVar16,10);
              (*(int *)(native_locals+60)) = 1;
              iVar5 = game_83c50d94((char *)*puVar16);
              (*(byte (*)[8])(native_locals+8))[uVar18] = (byte)iVar5;
            }
            else {
LAB_83c366a4:
              bVar3 = false;
            }
          }
          else if ((*(int *)(native_locals+20)) < 0x1d) {
            if ((*(int *)(native_locals+20)) == 1) goto LAB_83c366a4;
          }
          else {
            uVar6 = uVar18 + uVar17;
            if ((*(int *)(native_locals+20)) == 0x67) goto LAB_83c366b4;
          }
        }
        else if (((*(int *)(native_locals+20)) == 0x6a) || ((*(int *)(native_locals+20)) < 0x6a)) {
          (*(uint *)(native_locals+32)) = (int)((*(uint *)(native_locals+32)) + 1) % 2 & 0xff;
          (*(int *)(native_locals+56)) = 1;
          uVar14 = uVar17;
        }
        else if ((*(int *)(native_locals+20)) == 0x6c) {
          uVar6 = uVar18 + 1;
LAB_83c366b4:
          (*(int *)(native_locals+56)) = 1;
          if (uVar17 + 1 == 0) {
            trap(7);
          }
          uVar14 = uVar6 % (uVar17 + 1) & 0xff;
        }
        else if ((*(int *)(native_locals+20)) == 0x6d) {
          if ((*(int *)(native_locals+40)) + -5 <= (int)(*(uint *)(native_locals+44))) goto LAB_83c36044;
          (*(uint *)(native_locals+44)) = (*(uint *)(native_locals+44)) + 1 & 0xff;
          (*(int *)(native_locals+52)) = 1;
        }
        goto LAB_83c36014;
      }
      if ((*(uint *)(native_locals+44)) != 0) {
        (*(uint *)(native_locals+44)) = (*(uint *)(native_locals+44)) - 1 & 0xff;
        (*(int *)(native_locals+52)) = 1;
        goto LAB_83c36014;
      }
    }
    else {
      if ((*(int *)(native_locals+16)) == 0x144) {
        uVar6 = 1;
        if ((*(uint *)(native_locals+36)) < 0x65) {
          uVar6 = (*(uint *)(native_locals+36)) + 1 & 0xff;
        }
        (*(uint *)(native_locals+36)) = uVar6;
        if (uVar6 < 0x32) {
          if (uVar18 < uVar17) {
            iVar5 = (uint)DAT_83c6aed4 + ((uint)(*(byte (*)[8])(native_locals+0))[uVar18] + (uint)(*(byte (*)[8])(native_locals+8))[uVar18]) * 6;
            iVar7 = (uint)DAT_83c6aed6 + uVar18 * 0xe;
            uVar6 = 0xffffff;
LAB_83c36534:
            uVar19 = (iVar5 + 0x12) * 0x10000 >> 0x10;
            (*h1_gui->api_8dc)(uVar19,(iVar7 + 0x54) * 0x10000 >> 0x10,uVar19,
                               (iVar7 + 0x61) * 0x10000 >> 0x10,uVar6,0,0);
          }
          else {
            if ((*(uint *)(native_locals+32)) == 0) {
              sVar11 = DAT_83c6aed4 + 0x58;
              sVar10 = DAT_83c6aed4 + 0x40;
            }
            else {
              sVar11 = DAT_83c6aed4 + 0xb0;
              sVar10 = DAT_83c6aed4 + 0x98;
            }
            (*h1_gui->api_8e4)((int)sVar10,(int)((DAT_83c6aed6 + 0x90) * 0x10000) >> 0x10,
                               (int)sVar11,(int)((DAT_83c6aed6 + 0x9d) * 0x10000) >> 0x10,0xffffff,0
                              );
          }
        }
        else {
          if (uVar18 < uVar17) {
            iVar5 = (uint)DAT_83c6aed4 + ((uint)(*(byte (*)[8])(native_locals+0))[uVar18] + (uint)(*(byte (*)[8])(native_locals+8))[uVar18]) * 6;
            iVar7 = (uint)DAT_83c6aed6 + uVar18 * 0xe;
            uVar6 = 0;
            goto LAB_83c36534;
          }
          if ((*(uint *)(native_locals+32)) == 0) {
            iVar5 = DAT_83c6aed4 + 0x40;
            pHVar9 = h1_gui->api_910;
            argument2 = &DAT_83c6bf50;
          }
          else {
            iVar5 = DAT_83c6aed4 + 0x98;
            pHVar9 = h1_gui->api_910;
            argument2 = (undefined *)0x83c6bf58;
          }
          (*pHVar9)(iVar5 * 0x10000 >> 0x10,(int)((DAT_83c6aed6 + 0x90) * 0x10000) >> 0x10,
                    (uint)argument2,0);
        }
      }
LAB_83c36014:
      game_83c15d58(&(*(int *)(native_locals+16)));
      if ((*(int *)(native_locals+56)) == 1) {
        (*(int *)(native_locals+56)) = 0;
        if (uVar17 == uVar18) {
          (*h1_gui->api_910)((int)((DAT_83c6aed4 + 0x40) * 0x10000) >> 0x10,
                             (int)((DAT_83c6aed6 + 0x90) * 0x10000) >> 0x10,0x83c6bf50,0);
          (*h1_gui->api_910)((int)((DAT_83c6aed4 + 0x98) * 0x10000) >> 0x10,
                             (int)((DAT_83c6aed6 + 0x90) * 0x10000) >> 0x10,0x83c6bf58,0);
        }
        else {
          iVar5 = (uint)DAT_83c6aed6 + uVar18 * 0xe;
          uVar6 = (int)(((uint)DAT_83c6aed4 + ((uint)(*(byte (*)[8])(native_locals+0))[uVar18] + (uint)(*(byte (*)[8])(native_locals+8))[uVar18]) * 6
                        + 0x12) * 0x10000) >> 0x10;
          (*h1_gui->api_8dc)(uVar6,(iVar5 + 0x54) * 0x10000 >> 0x10,uVar6,
                             (iVar5 + 0x61) * 0x10000 >> 0x10,0xffffff,0,0);
        }
      }
      if ((*(int *)(native_locals+52)) == 1) {
        (*h1_gui->api_8e4)((int)((DAT_83c6aed4 + 0x10) * 0x10000) >> 0x10,
                           (int)((DAT_83c6aed6 + 0xc) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6aed4 + (uint)DAT_83c6aed8 + -0x10) * 0x10000) >>
                           0x10,(int)((DAT_83c6aed6 + 0x4e) * 0x10000) >> 0x10,0xffffff,0);
        (*(int *)(native_locals+52)) = 0;
        game_83c12f20(DAT_83c6aed4 + 0x10,DAT_83c6aed6 + 0xc,DAT_83c6aed4 + DAT_83c6aed8 + -0x10,
                     DAT_83c6aed6 + 0x4e,*(int *)((int)&DAT_83cc56ac + (*(int *)(native_locals+64))),(uchar)(*(uint *)(native_locals+44)),0,
                     '\0',1);
      }
      uVar18 = uVar14;
      if ((*(int *)(native_locals+60)) == 1) {
        uVar6 = (uint)(*(byte (*)[8])(native_locals+0))[uVar14];
        iVar5 = (uint)DAT_83c6aed6 + uVar14 * 0xe;
        (*h1_gui->api_8e4)((int)(((uint)DAT_83c6aed4 + uVar6 * 6 + 0x12) * 0x10000) >> 0x10,
                           (iVar5 + 0x54) * 0x10000 >> 0x10,
                           (int)(((uint)DAT_83c6aed4 + (uVar6 + (*(byte (*)[8])(native_locals+8))[uVar14]) * 6 + 0x12) *
                                0x10000) >> 0x10,(iVar5 + 0x61) * 0x10000 >> 0x10,0xffffff,0);
        (*(int *)(native_locals+60)) = 0;
        (*h1_gui->api_910)((int)(((uint)DAT_83c6aed4 + (uint)(*(byte (*)[8])(native_locals+0))[uVar14] * 6 + 0x12) * 0x10000)
                           >> 0x10,(int)(((uint)DAT_83c6aed6 + uVar14 * 0xe + 0x54) * 0x10000) >>
                                   0x10,*(uint *)(uVar14 * 4 + param_4),0);
      }
    }
LAB_83c36044:
    if (!bVar3) {
      pcVar15 = &DAT_83cc1080 + (*(uint *)(native_locals+48));
      (*h1_gui->api_900)(0xffffff,0);
      (*h1_gui->api_8fc)(0,0);
      (*h1_gui->api_864)((uint)argument0);
      if (*pcVar15 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+48)) * 0xc));
        *pcVar15 = '\0';
      }
      resource_release(uVar2);
      return (*(uint *)(native_locals+32));
    }
  } while( true );
}
