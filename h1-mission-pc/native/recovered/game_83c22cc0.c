#include "recovered.h"

uint game_83c22cc0(uint param_1,short param_2)

{
  _Alignas(16) byte native_locals[56];
  int in_v0;
  int iVar1;
  short sVar2;
  int iVar3;
  ushort uVar4;
  int iVar5;
  int in_a2;
  byte *pbVar6;
  ushort uVar7;
  short *psVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  ushort *puVar12;
  uint unaff_s4;
  int iVar13;
  int iVar14;




  iVar14 = in_v0 >> 0x10;
  iVar13 = (int)param_2;
  game_83c510ac((uchar *)param_1,'\0',in_a2);
  DAT_83c7944e = 0;
  (*(short *)(native_locals+0)) = 0;
  while (iVar1 = game_83c233e0(&(*(short *)(native_locals+0))), iVar1 != -1) {
    iVar1 = iVar1 * 0x14 + DAT_83cc1068;
    if (*(char *)(iVar1 + 10) == '\x04') {
      iVar10 = *(int *)(iVar1 + 0x10);
      psVar8 = *(short **)(iVar10 + 0x1c);
      if ((*psVar8 != 0) && (psVar8[0x16] == 0x304)) {
        puVar12 = *(ushort **)(iVar1 + 0xc);
        iVar1 = (((uint)*(ushort *)(iVar10 + 2) - (uint)*puVar12) - iVar14) + -0x10;
        iVar5 = iVar1 * 0x10000;
        iVar11 = iVar5 >> 0x10;
        iVar3 = (((uint)*(ushort *)(iVar10 + 4) - (uint)puVar12[1]) - iVar13) + -8;
        (*(ushort *)(native_locals+2)) = (ushort)iVar1;
        (*(ushort (*)[2])(native_locals+4))[0] = (ushort)iVar3;
        if (iVar11 < 0x1e1) {
          iVar3 = iVar3 * 0x10000;
          iVar1 = iVar3 >> 0x10;
          if (((iVar1 < 0x111) && (-1 < (int)(iVar11 + (uint)puVar12[2]))) &&
             (-1 < (int)(iVar1 + (uint)puVar12[3]))) {
            uVar9 = (uint)*(byte *)(psVar8 + 0x20);
            if (uVar9 == 0) {
              trap(7);
            }
            iVar1 = (*(byte *)(iVar10 + 0x14) * uVar9 + (uint)*(byte *)(iVar10 + 0x11) % uVar9) *
                    0x10000;
            unaff_s4 = iVar1 >> 0x10;
            game_83c2ed10(puVar12[4],(short)((uint)iVar5 >> 0x10),(short)((uint)iVar3 >> 0x10),
                         (ushort)((uint)iVar1 >> 0x10),DAT_83c7949c);
          }
        }
      }
    }
  }
  game_83c510ac(DAT_83c793d4,'\0',(int)DAT_83cc1060);
  DAT_83c7944e = 0;
  (*(short *)(native_locals+0)) = 0;
LAB_83c22e68:
  iVar1 = game_83c233e0(&(*(short *)(native_locals+0)));
  if (iVar1 == -1) {
    return 0xffffffff;
  }
  iVar10 = iVar1 * 0x14 + DAT_83cc1068;
  puVar12 = *(ushort **)(iVar10 + 0xc);
  switch(*(undefined1 *)(iVar10 + 10)) {
  default:
    goto switchD_83c22eb8_caseD_0;
  case 1:
    pbVar6 = *(byte **)(iVar1 * 0x14 + DAT_83cc1068 + 0x10);
    unaff_s4 = (uint)*pbVar6;
    if (pbVar6[1] == 0) {
      unaff_s4 = unaff_s4 + 1;
      uVar9 = game_83c1cfe0((uint)puVar12[4],(uint)puVar12[2],(uint)puVar12[3],1);
      if ((int)uVar9 <= (int)unaff_s4) {
        unaff_s4 = 0;
        pbVar6[1] = (byte)puVar12[7];
      }
      if (pbVar6[1] == 0) {
        pbVar6[1] = *(byte *)((int)puVar12 + 0xf);
      }
      *pbVar6 = (byte)unaff_s4;
    }
    psVar8 = (short *)(iVar1 * 0x14 + DAT_83cc1068);
    game_83c2c598((int)*psVar8,psVar8[1],(short *)&(*(ushort *)(native_locals+2)),(short *)(*(ushort (*)[2])(native_locals+4)));
    break;
  case 2:
    pbVar6 = *(byte **)(iVar1 * 0x14 + DAT_83cc1068 + 0x10);
    (*(ushort *)(native_locals+2)) = *(ushort *)(pbVar6 + 0x26);
    (*(ushort (*)[2])(native_locals+4))[0] = *(ushort *)(pbVar6 + 0x28);
    unaff_s4 = (int)(((int)(char)pbVar6[1] + (uint)*pbVar6 * 0x15) * 0x10000) >> 0x10;
    if ((pbVar6[0x21] == 0) || ((pbVar6[0x1a] != 1 && (pbVar6[0x1a] != 6)))) break;
    iVar10 = (((uint)(*(ushort *)(native_locals+2)) - (uint)*puVar12) - (uint)DAT_83c7941c) + -0x10;
    iVar11 = iVar10 * 0x10000 >> 0x10;
    iVar3 = (((uint)(*(ushort (*)[2])(native_locals+4))[0] - (uint)puVar12[1]) - (uint)DAT_83c7946a) + -8;
    (*(ushort *)(native_locals+2)) = (ushort)iVar10;
    (*(ushort (*)[2])(native_locals+4))[0] = (ushort)iVar3;
    if ((iVar11 < 0x1e1) &&
       (((iVar3 = iVar3 * 0x10000 >> 0x10, iVar3 < 0x111 && (-1 < (int)(iVar11 + (uint)puVar12[2])))
        && (-1 < (int)(iVar3 + (uint)puVar12[3]))))) {
      uVar7 = (ushort)pbVar6[0x20];
      uVar4 = *(ushort *)(pbVar6 + 0x1c);
      goto LAB_83c231a0;
    }
    goto LAB_83c22e68;
  case 4:
    goto switchD_83c22eb8_caseD_4;
  case 5:
    iVar10 = *(int *)(iVar1 * 0x14 + DAT_83cc1068 + 0x10);
    uVar9 = game_83c1cfe0((uint)puVar12[4],(uint)puVar12[2],(uint)puVar12[3],1);
    if (uVar9 < 0x19) {
      sVar2 = (short)*(char *)(iVar10 + 0xd) + (ushort)*(byte *)(iVar10 + 0xc) * 3;
    }
    else {
      sVar2 = (short)*(char *)(iVar10 + 0xd) + (ushort)*(byte *)(iVar10 + 0xc) * 0xb;
    }
    unaff_s4 = (uint)sVar2;
    (*(ushort (*)[2])(native_locals+4))[0] = *(ushort *)(iVar10 + 0x18);
    (*(ushort *)(native_locals+2)) = *(ushort *)(iVar10 + 0x16);
    break;
  case 6:
    pbVar6 = *(byte **)(iVar1 * 0x14 + DAT_83cc1068 + 0x10);
    if (pbVar6[0xb] == 3) {
      iVar10 = (int)(char)pbVar6[1] + (uint)*pbVar6 * 0x11;
    }
    else {
      iVar10 = (int)(char)pbVar6[1] + (uint)*pbVar6 * 8;
    }
    unaff_s4 = iVar10 * 0x10000 >> 0x10;
    (*(ushort (*)[2])(native_locals+4))[0] = *(ushort *)(pbVar6 + 0x16);
    (*(ushort *)(native_locals+2)) = *(ushort *)(pbVar6 + 0x14);
  }
  iVar10 = (((uint)(*(ushort *)(native_locals+2)) - (uint)*puVar12) - iVar14) + -0x10;
  iVar5 = iVar10 * 0x10000;
  iVar11 = iVar5 >> 0x10;
  iVar3 = (((uint)(*(ushort (*)[2])(native_locals+4))[0] - (uint)puVar12[1]) - iVar13) + -8;
  (*(ushort *)(native_locals+2)) = (ushort)iVar10;
  (*(ushort (*)[2])(native_locals+4))[0] = (ushort)iVar3;
  if (iVar11 < 0x1e1) {
    iVar3 = iVar3 * 0x10000;
    iVar10 = iVar3 >> 0x10;
    if (((iVar10 < 0x111) && (-1 < (int)(iVar11 + (uint)puVar12[2]))) &&
       (-1 < (int)(iVar10 + (uint)puVar12[3]))) {
      if ((DAT_83c79498 == 0) || (puVar12[5] == 0)) {
        uVar4 = puVar12[4];
      }
      else {
        game_83c1ccc4((uint)puVar12[5],puVar12[2],puVar12[3],unaff_s4 & 0xffff,
                     (short)((uint)iVar5 >> 0x10),(short)((uint)iVar3 >> 0x10),DAT_83c7949c,1,0x32);
        uVar4 = puVar12[4];
      }
      if (uVar4 != 0) {
        game_83c1c9b0((uint)uVar4,puVar12[2],puVar12[3],unaff_s4 & 0xffff,(*(ushort *)(native_locals+2)),(*(ushort (*)[2])(native_locals+4))[0],
                     DAT_83c7949c,1);
      }
      goto switchD_83c22eb8_caseD_0;
    }
  }
  goto LAB_83c22e68;
switchD_83c22eb8_caseD_4:
  iVar10 = *(int *)(iVar1 * 0x14 + DAT_83cc1068 + 0x10);
  psVar8 = *(short **)(iVar10 + 0x1c);
  if ((*psVar8 != 0) && (psVar8[0x16] != 0x304)) {
    iVar3 = (((uint)*(ushort *)(iVar10 + 2) - (uint)*puVar12) - iVar14) + -0x10;
    iVar11 = iVar3 * 0x10000 >> 0x10;
    iVar5 = (((uint)*(ushort *)(iVar10 + 4) - (uint)puVar12[1]) - iVar13) + -8;
    (*(ushort *)(native_locals+2)) = (ushort)iVar3;
    (*(ushort (*)[2])(native_locals+4))[0] = (ushort)iVar5;
    if (((iVar11 < 0x1e1) &&
        ((iVar3 = iVar5 * 0x10000 >> 0x10, iVar3 < 0x111 && (-1 < (int)(iVar11 + (uint)puVar12[2])))
        )) && (-1 < (int)(iVar3 + (uint)puVar12[3]))) {
      uVar9 = (uint)*(byte *)(psVar8 + 0x20);
      if (uVar9 == 0) {
        trap(7);
      }
      uVar4 = puVar12[4];
      iVar10 = (*(byte *)(iVar10 + 0x14) * uVar9 + (uint)*(byte *)(iVar10 + 0x11) % uVar9) * 0x10000
      ;
      unaff_s4 = iVar10 >> 0x10;
      uVar7 = (ushort)((uint)iVar10 >> 0x10);
LAB_83c231a0:
      game_83c2ed10(uVar4,(short)iVar11,(short)iVar3,uVar7,DAT_83c7949c);
switchD_83c22eb8_caseD_0:
      game_83c3b960(DAT_83cc1068 + iVar1 * 0x14,(short)unaff_s4);
      DAT_83c794f0 = DAT_83c794f0 + 1;
      if (0xf9 < DAT_83c794f0) {
        DAT_83c794f0 = 0;
      }
    }
  }
  goto LAB_83c22e68;
}
