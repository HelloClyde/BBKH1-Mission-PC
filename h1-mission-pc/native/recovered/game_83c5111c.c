#include "recovered.h"

/* WARNING: Type propagation algorithm not settling */

int game_83c5111c(uchar *param_1,uint *param_2,uint *param_3,uint param_4)

{
  _Alignas(16) byte native_locals[144];
  byte bVar1;
  char cVar2;
  undefined1 *puVar3;
  char *pcVar4;
  uint uVar5;
  byte bVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  char **ppcVar10;
  char **ppcVar11;
  byte *pbVar12;
  char *pcVar13;
  undefined4 *puVar14;
  uint *puVar15;
  int *piVar16;
  int iVar17;
  uint uVar18;














  bVar6 = *param_1;
  (*(char * *)(native_locals+68)) = s_0123456789abcdef_83c6ca60;
  iVar17 = 0;
LAB_83c5116c:
  uVar5 = (uint)bVar6;
  if (uVar5 == 0) {
LAB_83c51220:
    return iVar17;
  }
  if (uVar5 == 0x25) {
    (*(uint *)(native_locals+52)) = 0;
    (*(char * *)(native_locals+48)) = (char *)0x0;
    (*(char * *)(native_locals+60)) = (char *)0x0;
    pcVar13 = (char *)0xffffffff;
    (*(int *)(native_locals+64)) = 0;
    pbVar12 = param_1;
LAB_83c511d8:
    param_1 = pbVar12 + 1;
    uVar5 = (uint)*param_1;
    switch(uVar5) {
    case 0:
      goto LAB_83c51220;
    default:
      goto switchD_83c51200_caseD_1;
    case 0x20:
      iVar8 = 0x20;
      pbVar12 = param_1;
      if ((*(int *)(native_locals+64)) == 0) goto LAB_83c51214;
      goto LAB_83c511d8;
    case 0x23:
      (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 8;
      break;
    case 0x2a:
      puVar14 = (undefined4 *)((uint)((int)param_2 + 3) & 0xfffffffc);
      (*(char * *)(native_locals+60)) = (char *)*puVar14;
      param_2 = puVar14 + 1;
      pbVar12 = param_1;
      if ((int)(*(char * *)(native_locals+60)) < 0) {
        (*(char * *)(native_locals+60)) = (char *)-(int)(*(char * *)(native_locals+60));
        goto switchD_83c51200_caseD_2d;
      }
      goto LAB_83c511d8;
    case 0x2b:
      iVar8 = 0x2b;
LAB_83c51214:
      (*(int *)(native_locals+64)) = iVar8;
      pbVar12 = param_1;
      goto LAB_83c511d8;
    case 0x2d:
switchD_83c51200_caseD_2d:
      (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 0x10;
LAB_83c5128c:
      pbVar12 = param_1;
      goto LAB_83c511d8;
    case 0x2e:
      pbVar12 = pbVar12 + 2;
      bVar6 = *pbVar12;
      pcVar13 = (char *)0x0;
      if (bVar6 == 0x2a) {
        puVar14 = (undefined4 *)((uint)((int)param_2 + 3) & 0xfffffffc);
        pcVar13 = (char *)*puVar14;
        param_2 = puVar14 + 1;
      }
      else {
        while ((-1 < (char)bVar6 && (iVar8 = game_83c66000(bVar6), iVar8 != 0))) {
          bVar1 = *pbVar12;
          pbVar12 = pbVar12 + 1;
          bVar6 = *pbVar12;
          pcVar13 = (char *)((int)pcVar13 * 10 + (uint)bVar1 + -0x30);
        }
        pbVar12 = pbVar12 + -1;
      }
      if ((int)pcVar13 < -1) {
        pcVar13 = (char *)0xffffffff;
      }
      goto LAB_83c511d8;
    case 0x30:
      (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 0x20;
      break;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      pcVar4 = (char *)0x0;
      while( true ) {
        pbVar12 = param_1 + 1;
        pcVar4 = (char *)((int)pcVar4 * 10 + uVar5 + -0x30);
        if (((char)*pbVar12 < '\0') || (iVar8 = game_83c66000(*pbVar12), iVar8 == 0)) break;
        uVar5 = (uint)*pbVar12;
        param_1 = pbVar12;
      }
      (*(char * *)(native_locals+60)) = pcVar4;
      pbVar12 = param_1;
      goto LAB_83c511d8;
    case 0x44:
      (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 1;
    case 100:
    case 0x69:
      puVar3 = (undefined1 *)((int)param_2 + 3);
      if (((*(uint *)(native_locals+52)) & 4) == 0) {
        uVar5 = *(uint *)((uint)puVar3 & 0xfffffffc);
      }
      else {
        uVar5 = (uint)*(short *)((uint)puVar3 & 0xfffffffc);
      }
      param_2 = (uint *)(((uint)puVar3 & 0xfffffffc) + 4);
      if ((int)uVar5 < 0) {
        uVar5 = -uVar5;
        (*(int *)(native_locals+64)) = 0x2d;
      }
      uVar7 = 10;
LAB_83c513b0:
      (*(char * *)(native_locals+48)) = pcVar13;
      if (-1 < (int)pcVar13) {
        (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) & 0xffffffdf;
      }
      ppcVar11 = &(*(char * *)(native_locals+48));
      if ((uVar5 != 0) || (puVar3 = (*(undefined1 (*)[16])(native_locals+0)) + -(int)ppcVar11, pcVar13 != (char *)0x0))
      goto LAB_83c513dc;
      goto LAB_83c51438;
    case 0x4c:
      (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 2;
      goto LAB_83c5128c;
    case 0x4f:
      (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 1;
    case 0x6f:
      puVar3 = (undefined1 *)((int)param_2 + 3);
      if (((*(uint *)(native_locals+52)) & 4) == 0) {
        uVar5 = *(uint *)((uint)puVar3 & 0xfffffffc);
      }
      else {
        uVar5 = (uint)*(short *)((uint)puVar3 & 0xfffffffc);
      }
      param_2 = (uint *)(((uint)puVar3 & 0xfffffffc) + 4);
      uVar7 = 8;
LAB_83c51674:
      (*(int *)(native_locals+64)) = 0;
      goto LAB_83c513b0;
    case 0x55:
      (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 1;
    case 0x75:
      puVar3 = (undefined1 *)((int)param_2 + 3);
      if (((*(uint *)(native_locals+52)) & 4) == 0) {
        uVar5 = *(uint *)((uint)puVar3 & 0xfffffffc);
      }
      else {
        uVar5 = (uint)*(short *)((uint)puVar3 & 0xfffffffc);
      }
      param_2 = (uint *)(((uint)puVar3 & 0xfffffffc) + 4);
      uVar7 = 10;
      goto LAB_83c51674;
    case 0x58:
      (*(char * *)(native_locals+68)) = s_0123456789ABCDEF_83c6ca74;
    case 0x78:
      puVar3 = (undefined1 *)((int)param_2 + 3);
      if (((*(uint *)(native_locals+52)) & 4) == 0) {
        uVar5 = *(uint *)((uint)puVar3 & 0xfffffffc);
      }
      else {
        uVar5 = (uint)*(short *)((uint)puVar3 & 0xfffffffc);
      }
      param_2 = (uint *)(((uint)puVar3 & 0xfffffffc) + 4);
      uVar7 = 0x10;
      if (((*(uint *)(native_locals+52)) & 8) != 0) {
        if (uVar5 != 0) {
          (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 0x40;
        }
      }
      goto LAB_83c51674;
    case 99:
      puVar3 = (undefined1 *)((uint)((int)param_2 + 3) & 0xfffffffc);
      (*(undefined1 (*)[30])(native_locals+16))[0] = *puVar3;
      ppcVar11 = (char **)(*(undefined1 (*)[30])(native_locals+16));
      param_2 = (uint *)(puVar3 + 4);
      (*(char * *)(native_locals+56)) = (char *)0x1;
      (*(int *)(native_locals+64)) = 0;
      goto LAB_83c51440;
    case 0x68:
      goto switchD_83c51200_caseD_68;
    case 0x6c:
      (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 1;
      break;
    case 0x6e:
      if ((((*(uint *)(native_locals+52)) & 1) == 0) && (((*(uint *)(native_locals+52)) & 4) != 0)) {
        puVar14 = (undefined4 *)((uint)((int)param_2 + 3) & 0xfffffffc);
        param_2 = puVar14 + 1;
        *(short *)*puVar14 = (short)iVar17;
      }
      else {
        puVar14 = (undefined4 *)((uint)((int)param_2 + 3) & 0xfffffffc);
        param_2 = puVar14 + 1;
        *(int *)*puVar14 = iVar17;
      }
      goto LAB_83c51190;
    case 0x70:
      puVar15 = (uint *)((uint)((int)param_2 + 3) & 0xfffffffc);
      uVar5 = *puVar15;
      uVar7 = 0x10;
      param_2 = puVar15 + 1;
      goto LAB_83c51674;
    case 0x73:
      piVar16 = (int *)((uint)((int)param_2 + 3) & 0xfffffffc);
      ppcVar11 = (char **)*piVar16;
      param_2 = (uint *)(piVar16 + 1);
      if (ppcVar11 == (char **)0x0) {
        ppcVar11 = (char **)s__null__83c6ca88;
      }
      if ((int)pcVar13 < 0) {
        (*(char * *)(native_locals+56)) = (char *)game_83c50d94((char *)ppcVar11);
      }
      else {
        pcVar4 = game_83c50d10((char *)ppcVar11,0,(int)pcVar13);
        (*(char * *)(native_locals+56)) = pcVar13;
        if ((pcVar4 != (char *)0x0) &&
           ((*(char * *)(native_locals+56)) = pcVar4 + -(int)ppcVar11, (int)pcVar13 < (int)(pcVar4 + -(int)ppcVar11))) {
          (*(char * *)(native_locals+56)) = pcVar13;
        }
      }
      (*(int *)(native_locals+64)) = 0;
      goto LAB_83c51440;
    }
    pbVar12 = param_1;
    goto LAB_83c511d8;
  }
  if (uVar5 != 10) goto LAB_83c51184;
  (*(code *)param_3)(0xd,param_4);
  (*(code *)param_3)(10,param_4);
  iVar17 = iVar17 + 1;
  goto LAB_83c5118c;
switchD_83c51200_caseD_68:
  (*(uint *)(native_locals+52)) = (*(uint *)(native_locals+52)) | 4;
  pbVar12 = param_1;
  goto LAB_83c511d8;
LAB_83c513dc:
  do {
    ppcVar10 = ppcVar11;
    uVar18 = uVar5 / uVar7;
    if (uVar7 == 0) {
      trap(7);
    }
    ppcVar11 = (char **)((int)ppcVar10 + -1);
    cVar2 = (*(char * *)(native_locals+68))[uVar5 % uVar7];
    *(char *)ppcVar11 = cVar2;
    uVar5 = uVar18;
  } while (uVar18 != 0);
  (*(char * *)(native_locals+68)) = s_0123456789abcdef_83c6ca60;
  if ((((*(uint *)(native_locals+52)) & 8) == 0) || (uVar7 != 8)) {
LAB_83c51434:
    puVar3 = (*(undefined1 (*)[16])(native_locals+0)) + -(int)ppcVar11;
  }
  else {
    puVar3 = (*(undefined1 (*)[16])(native_locals+0)) + -(int)ppcVar11;
    if (cVar2 != '0') {
      ppcVar11 = (char **)((int)ppcVar10 + -2);
      *(char *)ppcVar11 = '0';
      goto LAB_83c51434;
    }
  }
LAB_83c51438:
  (*(char * *)(native_locals+56)) = puVar3 + 0x30;
LAB_83c51440:
  pcVar13 = (*(char * *)(native_locals+56));
  if ((*(int *)(native_locals+64)) != 0) {
    pcVar13 = (*(char * *)(native_locals+56)) + 1;
  }
  if (((*(uint *)(native_locals+52)) & 0x40) != 0) {
    pcVar13 = pcVar13 + 2;
  }
  (*(uint *)(native_locals+72)) = (*(uint *)(native_locals+52)) & 0x40;
  (*(uint *)(native_locals+76)) = (uint)((int)pcVar13 < (int)(*(char * *)(native_locals+48)));
  pcVar4 = pcVar13;
  if ((int)pcVar13 < (int)(*(char * *)(native_locals+48)) != 0) {
    pcVar4 = (*(char * *)(native_locals+48));
  }
  (*(uint *)(native_locals+80)) = (*(uint *)(native_locals+52)) & 0x30;
  uVar5 = (uint)((int)pcVar4 < (int)(*(char * *)(native_locals+60)));
  (*(uint *)(native_locals+84)) = uVar5;
  if (((((*(uint *)(native_locals+52)) & 0x30) == 0) && ((*(uint *)(native_locals+84)) = (uint)((int)pcVar4 < 0), (*(char * *)(native_locals+60)) != (char *)0x0)) &&
     ((*(uint *)(native_locals+84)) = uVar5, pcVar9 = pcVar4, uVar5 != 0)) {
    do {
      (*(code *)param_3)(0x20,param_4);
      pcVar9 = pcVar9 + 1;
    } while ((int)pcVar9 < (int)(*(char * *)(native_locals+60)));
  }
  if ((*(int *)(native_locals+64)) != 0) {
    (*(code *)param_3)((*(int *)(native_locals+64)),param_4);
  }
  if ((*(uint *)(native_locals+72)) != 0) {
    (*(code *)param_3)(0x30,param_4);
    (*(code *)param_3)((int)(char)*param_1,param_4);
  }
  if (((*(uint *)(native_locals+80)) == 0x20) && ((*(uint *)(native_locals+84)) != 0)) {
    iVar8 = (int)(*(char * *)(native_locals+60)) - (int)pcVar4;
    do {
      iVar8 = iVar8 + -1;
      (*(code *)param_3)(0x30,param_4);
    } while (iVar8 != 0);
  }
  pcVar9 = (*(char * *)(native_locals+56));
  if ((*(uint *)(native_locals+76)) != 0) {
    iVar8 = (int)(*(char * *)(native_locals+48)) - (int)pcVar13;
    do {
      iVar8 = iVar8 + -1;
      (*(code *)param_3)(0x30,param_4);
      pcVar9 = (*(char * *)(native_locals+56));
    } while (iVar8 != 0);
  }
  while (-1 < (int)(pcVar9 + -1)) {
    (*(code *)param_3)((int)*(char *)ppcVar11,param_4);
    ppcVar11 = (char **)((int)ppcVar11 + 1);
    pcVar9 = pcVar9 + -1;
  }
  if ((((*(uint *)(native_locals+52)) & 0x10) != 0) && ((*(uint *)(native_locals+84)) != 0)) {
    iVar8 = (int)(*(char * *)(native_locals+60)) - (int)pcVar4;
    do {
      iVar8 = iVar8 + -1;
      (*(code *)param_3)(0x20,param_4);
    } while (iVar8 != 0);
  }
  pcVar13 = (*(char * *)(native_locals+60));
  if ((*(uint *)(native_locals+84)) == 0) {
    pcVar13 = pcVar4;
  }
  iVar17 = iVar17 + (int)pcVar13;
LAB_83c51190:
  param_1 = param_1 + 1;
  bVar6 = *param_1;
  goto LAB_83c5116c;
switchD_83c51200_caseD_1:
  uVar5 = (uint)(char)*param_1;
LAB_83c51184:
  (*(code *)param_3)(uVar5,param_4);
LAB_83c5118c:
  iVar17 = iVar17 + 1;
  goto LAB_83c51190;
}
