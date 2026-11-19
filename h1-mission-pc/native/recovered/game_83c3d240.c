#include "recovered.h"

uint game_83c3d240(uint param_1,ushort *param_2,uint param_3,short param_4,short param_5,
                 short param_6,uint param_7,ushort *param_8,char param_9)

{
  _Alignas(16) byte native_locals[72];
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  H1GuiApi_8dc *pHVar7;
  byte *pbVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;





  iVar12 = (int)param_4;
  iVar13 = (int)param_5;
  uVar4 = (*h1_gui->api_8f4)((uint)(*(undefined1 (*)[2])(native_locals+0)),param_1);
  uVar6 = 0;
  if (uVar4 != 0) {
    if (param_9 == '\0') {
      if (0 < iVar12) {
        iVar13 = 0;
        iVar11 = 0;
        if (0 < (short)(*(ushort *)(native_locals+4))) {
          do {
            iVar10 = 0;
            if (0 < (int)((uint)(*(ushort *)(native_locals+2)) << 0x10)) {
              do {
                pbVar8 = (byte *)(uVar4 + iVar13);
                iVar9 = (iVar10 + 1) * 0x10000;
                iVar10 = iVar9 >> 0x10;
                *pbVar8 = *pbVar8 - (char)((int)((uint)*pbVar8 * iVar12) >> 7);
                pbVar8[1] = pbVar8[1] - (char)((int)((uint)pbVar8[1] * iVar12) >> 7);
                pbVar8[2] = pbVar8[2] - (char)((int)((uint)pbVar8[2] * iVar12) >> 7);
                iVar13 = iVar13 + (uint)((*(ushort *)(native_locals+10)) >> 3);
              } while (iVar9 < (int)((uint)(*(ushort *)(native_locals+2)) << 0x10));
            }
            iVar10 = (iVar11 + 1) * 0x10000;
            iVar11 = iVar10 >> 0x10;
          } while (iVar10 < (int)((uint)(*(ushort *)(native_locals+4)) << 0x10));
        }
      }
    }
    else {
      uVar2 = *param_8;
      *param_8 = uVar2 - 1;
      if ((iVar13 < 1) ||
         (((int)((uint)(ushort)(uVar2 - 1) << 0x10) < 1 &&
          (uVar6 = (*h1_gui->api_88c)(), uVar6 != ((int)uVar6 / 100) * 100)))) {
        if (0 < iVar12) {
          iVar13 = 0;
          iVar11 = 0;
          if (0 < (short)(*(ushort *)(native_locals+4))) {
            do {
              iVar10 = 0;
              if (0 < (int)((uint)(*(ushort *)(native_locals+2)) << 0x10)) {
                do {
                  pbVar8 = (byte *)(uVar4 + iVar13);
                  iVar10 = (iVar10 + 1) * 0x10000 >> 0x10;
                  *pbVar8 = *pbVar8 - (char)((int)((uint)*pbVar8 * iVar12) >> 7);
                  pbVar8[1] = pbVar8[1] - (char)((int)((uint)pbVar8[1] * iVar12) >> 7);
                  pbVar8[2] = pbVar8[2] - (char)((int)((uint)pbVar8[2] * iVar12) >> 7);
                  iVar13 = iVar13 + (uint)((*(ushort *)(native_locals+10)) >> 3);
                } while (iVar10 < (short)(*(ushort *)(native_locals+2)));
              }
              iVar10 = (iVar11 + 1) * 0x10000;
              iVar11 = iVar10 >> 0x10;
            } while (iVar10 < (int)((uint)(*(ushort *)(native_locals+4)) << 0x10));
          }
        }
      }
      else {
        uVar5 = game_83c67e00();
        uVar6 = uVar5 + 3;
        if (-1 < (int)uVar5) {
          uVar6 = uVar5;
        }
        *param_8 = (short)uVar5 + (short)((int)uVar6 >> 2) * -4;
        iVar12 = 0;
        iVar11 = 0;
        if (0 < (short)(*(ushort *)(native_locals+4))) {
          do {
            iVar10 = 0;
            if (0 < (int)((uint)(*(ushort *)(native_locals+2)) << 0x10)) {
              do {
                pbVar8 = (byte *)(uVar4 + iVar12);
                uVar6 = (uint)*pbVar8 + ((int)((uint)*pbVar8 * iVar13) >> 7) & 0xffff;
                if (uVar6 < 0x100) {
                  *pbVar8 = (byte)uVar6;
                }
                else {
                  *pbVar8 = 0xff;
                }
                uVar6 = (uint)pbVar8[1] + ((int)((uint)pbVar8[1] * iVar13) >> 7) & 0xffff;
                if (uVar6 < 0x100) {
                  pbVar8[1] = (byte)uVar6;
                }
                else {
                  pbVar8[1] = 0xff;
                }
                uVar6 = (uint)pbVar8[2] + ((int)((uint)pbVar8[2] * iVar13) >> 7) & 0xffff;
                if (uVar6 < 0x100) {
                  pbVar8[2] = (byte)uVar6;
                }
                else {
                  pbVar8[2] = 0xff;
                }
                iVar10 = (iVar10 + 1) * 0x10000 >> 0x10;
                iVar12 = iVar12 + (uint)((*(ushort *)(native_locals+10)) >> 3);
              } while (iVar10 < (short)(*(ushort *)(native_locals+2)));
            }
            iVar10 = (iVar11 + 1) * 0x10000;
            iVar11 = iVar10 >> 0x10;
          } while (iVar10 < (int)((uint)(*(ushort *)(native_locals+4)) << 0x10));
        }
      }
    }
    iVar12 = 0;
    uVar6 = (*h1_gui->api_8f8)(uVar4,param_1);
    if ((param_3 & 0xff) != 0) {
      do {
        iVar13 = (uint)param_2[1] + (int)(char)param_2[3];
        *param_2 = *param_2 + (short)*(char *)((int)param_2 + 7);
        *(char *)((int)param_2 + 5) = *(char *)((int)param_2 + 5) + -1;
        param_2[1] = (ushort)iVar13;
        if ((*(char *)((int)param_2 + 9) == '\x02') || (0x110 < iVar13 * 0x10000 >> 0x10)) {
          uVar6 = (*h1_gui->api_88c)();
          *param_2 = ((short)uVar6 + (short)((int)uVar6 / 0x2a8) * -0x2a8) - 100;
          uVar6 = game_83c67e00();
          param_2[1] = (short)uVar6 + (short)((int)uVar6 / 5) * -5;
          uVar4 = game_83c67e00();
          iVar13 = (int)DAT_83cc65a1;
          uVar6 = uVar4 + 3;
          if (-1 < (int)uVar4) {
            uVar6 = uVar4;
          }
          if (iVar13 < 0) {
            iVar13 = iVar13 + 3;
          }
          *(char *)(param_2 + 2) =
               (char)uVar4 + (char)((int)uVar6 >> 2) * -4 + (char)(iVar13 >> 2) + '\x03';
          uVar6 = game_83c67e00();
          *(char *)((int)param_2 + 5) = (char)uVar6 + (char)((int)uVar6 / 0xe) * -0xe + '\x01';
          *(char *)(param_2 + 3) = DAT_83cc65a1;
          *(char *)((int)param_2 + 7) = (char)((int)((uint)(byte)param_2[2] * (int)param_6) >> 7);
          uVar6 = game_83c67e00();
          *(undefined1 *)((int)param_2 + 9) = 1;
          *(char *)(param_2 + 4) =
               (char)uVar6 +
               ((char)((ulonglong)((longlong)(int)uVar6 * 0x55555556) >> 0x20) -
               (char)((int)uVar6 >> 0x1f)) * -3 + '\x01';
        }
        if ((*(char *)((int)param_2 + 5) == '\0') && (*(char *)((int)param_2 + 9) == '\x01')) {
          *(undefined1 *)((int)param_2 + 9) = 2;
        }
        uVar3 = *param_2;
        uVar2 = param_2[1];
        uVar4 = (uint)uVar2;
        cVar1 = (char)param_2[4];
        iVar13 = uVar4 + (byte)param_2[2];
        uVar6 = (int)(((uint)uVar3 + ((int)((uint)(byte)param_2[2] * (int)param_6) >> 7)) * 0x10000)
                >> 0x10;
        if (cVar1 == '\x01') {
          if (*(char *)((int)param_2 + 9) != '\x01') {
            (*h1_gui->api_8dc)((int)(short)uVar3,(int)(short)uVar2,(int)(short)uVar3,
                               (int)((uVar4 + 2) * 0x10000) >> 0x10,0xa5a5a5,0,param_1);
            uVar6 = (int)((*param_2 + 1) * 0x10000) >> 0x10;
            (*h1_gui->api_8dc)(uVar6,(int)(short)param_2[1],uVar6,
                               (int)((param_2[1] + 2) * 0x10000) >> 0x10,0xa5a5a5,0,param_1);
            uVar6 = (uint)*param_2;
            uVar4 = (uint)param_2[1];
            uVar5 = 0xa5a5a5;
            goto LAB_83c3d70c;
          }
          uVar5 = 0xa5a5a5;
LAB_83c3d754:
          pHVar7 = h1_gui->api_8dc;
          uVar4 = (uint)(short)uVar3;
LAB_83c3d740:
          (*pHVar7)(uVar4,(int)(short)uVar2,uVar6,iVar13 * 0x10000 >> 0x10,uVar5,0,param_1);
        }
        else {
          if (cVar1 == '\x02') {
            if (*(char *)((int)param_2 + 9) == '\x01') {
              uVar5 = 0x555555;
              goto LAB_83c3d754;
            }
            (*h1_gui->api_8dc)((int)(short)uVar3,(int)(short)uVar2,(int)(short)uVar3,
                               (int)((uVar4 + 2) * 0x10000) >> 0x10,0x555555,0,param_1);
            uVar6 = (int)((*param_2 + 1) * 0x10000) >> 0x10;
            (*h1_gui->api_8dc)(uVar6,(int)(short)param_2[1],uVar6,
                               (int)((param_2[1] + 2) * 0x10000) >> 0x10,0x555555,0,param_1);
            uVar6 = (uint)*param_2;
            uVar4 = (uint)param_2[1];
            uVar5 = 0x555555;
LAB_83c3d70c:
            iVar13 = uVar4 + 2;
            uVar2 = param_2[1];
            pHVar7 = h1_gui->api_8dc;
            uVar4 = (int)((uVar6 + 2) * 0x10000) >> 0x10;
            uVar6 = uVar4;
            goto LAB_83c3d740;
          }
          if (cVar1 == '\x03') {
            if (*(char *)((int)param_2 + 9) == '\x01') {
              uVar5 = 0x656565;
              goto LAB_83c3d754;
            }
            (*h1_gui->api_8dc)((int)(short)uVar3,(int)(short)uVar2,(int)(short)uVar3,
                               (int)((uVar4 + 2) * 0x10000) >> 0x10,0x656565,0,param_1);
            uVar6 = (int)((*param_2 + 1) * 0x10000) >> 0x10;
            (*h1_gui->api_8dc)(uVar6,(int)(short)param_2[1],uVar6,
                               (int)((param_2[1] + 2) * 0x10000) >> 0x10,0x656565,0,param_1);
            uVar6 = (uint)*param_2;
            uVar4 = (uint)param_2[1];
            uVar5 = 0x656565;
            goto LAB_83c3d70c;
          }
        }
        uVar6 = (iVar12 + 1) * 0x10000;
        iVar12 = (int)uVar6 >> 0x10;
        param_2 = param_2 + 6;
      } while (iVar12 < (int)(param_3 & 0xff));
    }
  }
  return uVar6;
}
