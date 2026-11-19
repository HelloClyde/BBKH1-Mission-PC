
uint FUN_83c080e4(int param_1)

{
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
  int iStack_c0;
  uint uStack_bc;
  undefined4 uStack_b8;
  int aiStack_b0 [8];
  int aiStack_90 [8];
  uint uStack_70;
  uint uStack_6c;
  uint uStack_68;
  int iStack_64;
  int iStack_60;
  uint uStack_5c;
  int iStack_58;
  uint uStack_54;
  uint uStack_50;
  uint uStack_4c;
  uint uStack_48;
  uint uStack_44;
  uint uStack_40;
  uint uStack_3c;
  uint uStack_38;
  uint uStack_34;
  uint uStack_30;
  uint uStack_2c;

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
      iStack_64 = 1;
      (*h1_gui->api_8fc)(0,argument1);
      iStack_60 = 1;
      uStack_5c = 0xff;
      (*h1_gui->api_908)(0,argument1);
      uStack_54 = 0xff;
      iStack_58 = 0;
      (*h1_gui->api_8a0)(argument1,0);
      FUN_83c3c1cc(0x2715,aiStack_b0);
      FUN_83c3c1cc(0x2714,aiStack_90);
      FUN_83c3c110(4,aiStack_b0,1,1);
      FUN_83c37b40(99,'\x01',0x14);
      uStack_6c = (uint)DAT_83c793a8;
      FUN_83c37b40(99,'\x01',9);
      uStack_68 = (uint)DAT_83c793a8;
      uStack_50 = 0;
      (*h1_gui->api_8a0)(uVar4,argument1);
      FUN_83c37b40(99,'\x01',0x11);
      uVar13 = (uint)DAT_83c793a8;
      FUN_83c37b40(99,'\x01',0x12);
      uStack_70 = (uint)DAT_83c793a8;
      FUN_83c37b40(99,'\x01',0x10);
      uVar2 = DAT_83c793a8;
      uStack_3c = (uint)*(ushort *)(param_1 + 0x1c);
      iStack_c0 = 0x144;
      uStack_38 = (uint)*(ushort *)(param_1 + 0x1e);
      uStack_4c = 0;
      uStack_48 = 0;
      uStack_34 = (uint)*(ushort *)(param_1 + 0x20);
      uStack_44 = 0;
      uStack_40 = 0;
      uStack_30 = (uint)*(ushort *)(param_1 + 0x22);
      uVar11 = (uint)DAT_83c793a8;
      uVar12 = (uint)*(ushort *)(param_1 + 0x72);
      uStack_2c = (uint)*(ushort *)(param_1 + 0x24);
      (*h1_gui->api_858)(0x144,uStack_bc,uStack_b8);
      do {
        (*h1_gui->api_854)((uint)&iStack_c0);
        if (iStack_c0 == 2) {
          iVar9 = (int)(short)uStack_b8;
          uStack_5c = 0xff;
          iStack_60 = 1;
          iVar10 = (int)uStack_b8 >> 0x10;
          if ((((DAT_83c6ab34 + 0x12e < iVar9) && (iVar9 < DAT_83c6ab34 + 0x14e)) &&
              (DAT_83c6ab36 + 3 < iVar10)) && (iVar10 < DAT_83c6ab36 + 0x18)) {
            iStack_c0 = 0x10;
            uStack_bc = 1;
            (*h1_gui->api_858)(0x10,1,uStack_b8);
            FUN_83c3c110(4,aiStack_b0,1,1);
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
                uVar8 = uStack_50 + 1;
                break;
              case 1:
                uVar8 = uStack_50 - 1;
                if (uStack_50 == 0) goto LAB_83c083c8;
                uVar12 = uVar12 + 1;
                break;
              case 2:
                if (uVar12 != 0) {
                  uStack_4c = uStack_4c + 1 & 0xffff;
                  uVar12 = uVar12 - 1;
                  FUN_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)uStack_4c + (short)uStack_38;
                  goto LAB_83c09564;
                }
                goto LAB_83c083c8;
              case 3:
                if (uStack_4c != 0) {
                  uStack_4c = uStack_4c - 1 & 0xffff;
                  uVar12 = uVar12 + 1;
                  FUN_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)uStack_4c + (short)uStack_38;
LAB_83c09564:
                  uVar12 = uVar12 & 0xffff;
                  *(short *)(param_1 + 0x1e) = sVar3;
                  goto LAB_83c094f0;
                }
                goto LAB_83c083c8;
              case 4:
                if (uVar12 != 0) {
                  uStack_48 = uStack_48 + 1 & 0xffff;
                  uVar12 = uVar12 - 1;
                  FUN_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)uStack_48 + (short)uStack_34;
                  goto LAB_83c095e0;
                }
                goto LAB_83c083c8;
              case 5:
                if (uStack_48 != 0) {
                  uStack_48 = uStack_48 - 1 & 0xffff;
                  uVar12 = uVar12 + 1;
                  FUN_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)uStack_48 + (short)uStack_34;
LAB_83c095e0:
                  uVar12 = uVar12 & 0xffff;
                  *(short *)(param_1 + 0x20) = sVar3;
                  goto LAB_83c094f0;
                }
                goto LAB_83c083c8;
              case 6:
                if (uVar12 != 0) {
                  uStack_44 = uStack_44 + 1 & 0xffff;
                  uVar12 = uVar12 - 1;
                  FUN_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)uStack_44 + (short)uStack_30;
                  goto LAB_83c0965c;
                }
                goto LAB_83c083c8;
              case 7:
                if (uStack_44 != 0) {
                  uStack_44 = uStack_44 - 1 & 0xffff;
                  uVar12 = uVar12 + 1;
                  FUN_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)uStack_44 + (short)uStack_30;
LAB_83c0965c:
                  uVar12 = uVar12 & 0xffff;
                  *(short *)(param_1 + 0x22) = sVar3;
                  goto LAB_83c094f0;
                }
                goto LAB_83c083c8;
              case 8:
                if (uVar12 != 0) {
                  uStack_40 = uStack_40 + 1 & 0xffff;
                  uVar12 = uVar12 - 1;
                  FUN_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)uStack_40 + (short)uStack_2c;
                  goto LAB_83c096d8;
                }
                goto LAB_83c083c8;
              case 9:
                if (uStack_40 != 0) {
                  uStack_40 = uStack_40 - 1 & 0xffff;
                  uVar12 = uVar12 + 1;
                  FUN_83c013b0(param_1,'\n','\0');
                  sVar3 = (short)uStack_40 + (short)uStack_2c;
LAB_83c096d8:
                  uVar12 = uVar12 & 0xffff;
                  *(short *)(param_1 + 0x24) = sVar3;
                  goto LAB_83c094f0;
                }
                goto LAB_83c083c8;
              default:
                goto switchD_83c094ac_default;
              }
              uStack_50 = uVar8 & 0xffff;
              uVar12 = uVar12 & 0xffff;
              FUN_83c013b0(param_1,'\n','\0');
              *(short *)(param_1 + 0x1c) = (short)uStack_50 + (short)uStack_3c;
LAB_83c094f0:
              FUN_83c06774(param_1);
              FUN_83c013b0(param_1,'\n','\x01');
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
            if ((uVar8 != 3) || (iStack_58 != 0)) {
              iStack_c0 = 0x10;
              uStack_bc = 1;
              (*h1_gui->api_858)(0x10,1,uStack_b8);
              FUN_83c3c110(4,aiStack_b0,1,1);
              uStack_54 = uVar8;
              goto LAB_83c09410;
            }
            iStack_58 = 1;
          }
        }
        else {
          if (iStack_c0 < 3) {
            iVar9 = (int)(short)uStack_b8;
            if (iStack_c0 == 1) {
              iVar10 = (int)uStack_b8._2_2_;
              if (((DAT_83c6ab34 + 0x91 < iVar9) && (iVar9 < DAT_83c6ab34 + 0xb0)) &&
                 ((DAT_83c6ab36 + 0x55 < iVar10 && (uVar8 = 0, iVar10 < DAT_83c6ab36 + 0xb8)))) {
                iVar5 = 0;
                do {
                  iVar6 = (int)DAT_83c6ab34 + (int)*(short *)((int)&DAT_83c6ab88 + iVar5);
                  if (((iVar6 < iVar9) && (iVar9 < iVar6 + 0x10)) &&
                     ((iVar5 = (int)DAT_83c6ab36 + (int)*(short *)((int)&DAT_83c6ab8a + iVar5),
                      iVar5 < iVar10 && (iVar10 < iVar5 + 0x10)))) {
                    iStack_60 = 1;
                    uStack_5c = uVar8;
                    FUN_83c3c110(5,aiStack_90,1,1);
                  }
                  uVar8 = uVar8 + 1 & 0xff;
                  iVar5 = uVar8 << 2;
                } while (uVar8 < 10);
              }
            }
          }
          else if (iStack_c0 == 0x10) {
            if (DAT_83cc1032 == uStack_bc) {
              uStack_bc = 1;
              (*h1_gui->api_858)(0x10,1,uStack_b8);
              goto switchD_83c094ac_default;
            }
            if (uStack_bc == 1) {
              iStack_64 = 0;
              *(short *)(param_1 + 0x72) =
                   *(short *)(param_1 + 0x72) -
                   ((short)uStack_50 + (short)uStack_4c + (short)uStack_48 + (short)uStack_44 +
                   (short)uStack_40);
            }
          }
LAB_83c083c8:
          FUN_83c15d58(&iStack_c0);
          if (iStack_60 == 1) {
            (*h1_gui->api_8a0)(argument1,uVar4);
            FUN_83c1dcc4(uStack_6c,0,0,0x1e0,0x110,0,0,argument1,0,0x28);
            FUN_83c1daf8(uVar13,DAT_83c6ab34,DAT_83c6ab36,DAT_83c6ab38,DAT_83c6ab3a,0,0,argument1,1)
            ;
            FUN_83c1daf8(uStack_68,DAT_83c6aae0,DAT_83c6aae2,0x1a,0x12,DAT_83c6ab00,DAT_83c6ab02,
                         argument1,1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab3c,DAT_83c6ab36 + DAT_83c6ab3e,
                         (uint)*(ushort *)(param_1 + 0x1c),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab40,DAT_83c6ab36 + DAT_83c6ab42,
                         (uint)*(ushort *)(param_1 + 0x1e),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab44,DAT_83c6ab36 + DAT_83c6ab46,
                         (uint)*(ushort *)(param_1 + 0x20),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab48,DAT_83c6ab36 + DAT_83c6ab4a,
                         (uint)*(ushort *)(param_1 + 0x22),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab4c,DAT_83c6ab36 + DAT_83c6ab4e,
                         (uint)*(ushort *)(param_1 + 0x24),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab50,DAT_83c6ab36 + DAT_83c6ab52,
                         (uint)*(ushort *)(param_1 + 0x6c),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + (short)DAT_83c6ab54,DAT_83c6ab36 + DAT_83c6ab54._2_2_,
                         (uint)*(ushort *)(param_1 + 0x38),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab58,DAT_83c6ab36 + DAT_83c6ab5a,
                         *(uint *)(param_1 + 0x3c),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,'\a','\x01'
                         ,'\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab5c,DAT_83c6ab36 + DAT_83c6ab5e,
                         (uint)*(ushort *)(param_1 + 0x62),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab60,DAT_83c6ab36 + DAT_83c6ab62,
                         (uint)*(ushort *)(param_1 + 0x4c),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab64,DAT_83c6ab36 + DAT_83c6ab66,
                         (uint)*(ushort *)(param_1 + 0x52),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab68,DAT_83c6ab36 + DAT_83c6ab6a,
                         (uint)*(ushort *)(param_1 + 0x58),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab6c,DAT_83c6ab36 + DAT_83c6ab6e,
                         (uint)*(ushort *)(param_1 + 0x6e),uVar2,DAT_83c6ab24,(uint)DAT_83c6ab26,
                         '\a','\x01','\0',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab70,DAT_83c6ab36 + DAT_83c6ab72,uVar12,uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            FUN_83c16088(DAT_83c6ab34 + (short)DAT_83c6ab74,DAT_83c6ab36 + DAT_83c6ab74._2_2_,
                         uStack_50,uVar2,DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',
                         argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab78,DAT_83c6ab36 + DAT_83c6ab7a,uStack_4c,uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab7c,DAT_83c6ab36 + DAT_83c6ab7e,uStack_48,uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab80,DAT_83c6ab36 + DAT_83c6ab82,uStack_44,uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            FUN_83c16088(DAT_83c6ab34 + DAT_83c6ab84,DAT_83c6ab36 + DAT_83c6ab86,uStack_40,uVar2,
                         DAT_83c6ab1c,(uint)DAT_83c6ab1e,'\x02','\0','\x01',argument1);
            iStack_60 = 0;
            if (uStack_5c != 0xff) {
              FUN_83c1daf8(uStack_70,DAT_83c6ab34 + (&DAT_83c6ab88)[uStack_5c * 2],
                           DAT_83c6ab36 + (&DAT_83c6ab8a)[uStack_5c * 2],0x10,0x10,0,
                           ((ushort)uStack_5c & 1) * 0x11,argument1,0);
            }
            (*h1_gui->api_8a0)(0,argument1);
          }
        }
switchD_83c094ac_default:
      } while (iStack_64 != 0);
      (*h1_gui->api_8a0)(0,uVar4);
      (*h1_gui->api_89c)(uVar4);
      (*h1_gui->api_89c)(argument1);
      if ((&DAT_83cc1080)[uVar13] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar13 * 0xc));
        (&DAT_83cc1080)[uVar13] = '\0';
      }
      pcVar7 = &DAT_83cc1080 + uStack_70;
      if (*pcVar7 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uStack_70 * 0xc));
        *pcVar7 = '\0';
      }
      pcVar7 = &DAT_83cc1080 + uStack_6c;
      if (*pcVar7 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uStack_6c * 0xc));
        *pcVar7 = '\0';
      }
      if ((&DAT_83cc1080)[uVar11] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar11 * 0xc));
        (&DAT_83cc1080)[uVar11] = '\0';
      }
      pcVar7 = &DAT_83cc1080 + uStack_68;
      if (*pcVar7 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uStack_68 * 0xc));
        *pcVar7 = '\0';
      }
      FUN_83c3c110(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)aiStack_b0);
      FUN_83c1da20(0x2715);
      FUN_83c3c110(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)aiStack_90);
      uVar4 = FUN_83c1da20(0x2714);
      if (((uStack_54 - 1 & 0xff) < 7) && (uVar4 = 0x10, uStack_54 != 3)) {
        bVar1 = uStack_54 < 8;
        iStack_c0 = 0x10;
        switch(uStack_54) {
        case 1:
          uStack_bc = (uint)DAT_83cc1034;
          break;
        case 2:
          uStack_bc = (uint)DAT_83cc1030;
          break;
        case 4:
          uStack_bc = (uint)DAT_83cc103c;
          break;
        case 5:
          uStack_bc = (uint)DAT_83cc103a;
          break;
        case 6:
          uStack_bc = 1;
          break;
        case 7:
          uStack_bc = (uint)DAT_83cc1044;
        }
        (*h1_gui->api_858)(0x10,uStack_bc,uStack_b8);
        iStack_c0 = 2;
        if (bVar1) {
          /* The eight-way click location switch at 0x83c0859c.
           * Recovered directly from its six coordinate-building branches. */
          static const uint16_t button_x[8] = {0,0x2b,0x46,0,0x17c,0x19a,0x1b6,0x1d1};
          uStack_b8 = ((uint)(*(int16_t *)0x83c6aaceu + 8) << 16)
                     + *(int16_t *)0x83c6aaccu + button_x[uStack_54];
          uVar4 = (*h1_gui->api_858)(2,uStack_bc,uStack_b8);
          return uVar4;
        }
        uVar4 = (*h1_gui->api_858)(2,uStack_bc,uStack_b8);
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
