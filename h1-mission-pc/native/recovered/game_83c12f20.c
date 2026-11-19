#include "recovered.h"

uint game_83c12f20(short param_1,short param_2,short param_3,short param_4,int param_5,uchar param_6,
                 uint param_7,char param_8,uint param_9)

{
  _Alignas(16) byte native_locals[88];
  short sVar1;
  uint uVar2;
  uchar *puVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint argument0;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;








  uVar2 = (uint)param_6;
  uVar6 = (uint)param_1;
  (*(uint *)(native_locals+8)) = (uint)param_2;
  (*(int *)(native_locals+12)) = (int)param_4;
  iVar10 = (int)param_3;
  uVar9 = 0;
  uVar5 = 0;
  if (param_5 != 0) {
    if (param_8 == '\0') {
      (*(int *)(native_locals+20)) = 0xc;
      (*(int *)(native_locals+24)) = 6;
      (*(int *)(native_locals+28)) = 0xd;
    }
    else if (param_8 == '\x03') {
      (*(int *)(native_locals+20)) = 0x10;
      (*(int *)(native_locals+24)) = 8;
      (*(int *)(native_locals+28)) = 0x10;
    }
    iVar8 = (*(uint *)(native_locals+8)) + (*(int *)(native_locals+28));
    argument0 = uVar6;
    uVar7 = uVar6;
    (*(uint *)(native_locals+16)) = uVar2;
    while( true ) {
      uVar2 = game_83c50d94((char *)param_5);
      uVar2 = (uint)(uVar2 < uVar5);
      if (uVar2 != 0) break;
      game_83c510ac((*(uchar (*)[8])(native_locals+0)),'\0',3);
      puVar3 = (uchar *)(param_5 + uVar5);
      sVar1 = (short)iVar8;
      if ((char)*puVar3 < '\0') {
        if (uVar9 < (*(uint *)(native_locals+16))) {
          iVar4 = uVar7 + (*(int *)(native_locals+20));
          if (iVar10 < iVar4) {
            uVar9 = uVar9 + 1 & 0xff;
            uVar5 = uVar5 - 2 & 0xffff;
            iVar4 = ((int)((uVar6 - (*(int *)(native_locals+20))) * 0x10000) >> 0x10) + (*(int *)(native_locals+20));
          }
          uVar7 = (uint)(short)iVar4;
        }
        else {
          iVar4 = argument0 + (*(int *)(native_locals+20));
          if (iVar10 < iVar4) {
            iVar8 = iVar8 + (*(int *)(native_locals+28));
            (*(uint *)(native_locals+8)) = (uint)sVar1;
            if ((*(int *)(native_locals+12)) < iVar8) {
              return (*(uint *)(native_locals+8));
            }
            uVar9 = uVar9 + 1 & 0xff;
            iVar4 = uVar6 + (*(int *)(native_locals+20));
            argument0 = uVar6;
          }
          game_83c510d4((*(uchar (*)[8])(native_locals+0)),puVar3,2);
          (*h1_gui->api_914)(argument0,(*(uint *)(native_locals+8)),(uint)(*(uchar (*)[8])(native_locals+0)),param_7,param_9);
          argument0 = (uint)(short)iVar4;
        }
        uVar5 = uVar5 + 2;
      }
      else {
        if (uVar9 < (*(uint *)(native_locals+16))) {
          iVar4 = uVar7 + (*(int *)(native_locals+24));
          if (iVar10 < iVar4) {
            uVar9 = uVar9 + 1 & 0xff;
            uVar5 = uVar5 - 1 & 0xffff;
            iVar4 = ((int)((uVar6 - (*(int *)(native_locals+24))) * 0x10000) >> 0x10) + (*(int *)(native_locals+24));
          }
          uVar7 = iVar4 * 0x10000 >> 0x10;
        }
        else {
          iVar4 = argument0 + (*(int *)(native_locals+24));
          if (iVar10 < iVar4) {
            iVar8 = iVar8 + (*(int *)(native_locals+28));
            (*(uint *)(native_locals+8)) = (uint)sVar1;
            if ((*(int *)(native_locals+12)) < iVar8) {
              return (*(uint *)(native_locals+8));
            }
            uVar9 = uVar9 + 1 & 0xff;
            iVar4 = uVar6 + (*(int *)(native_locals+24));
            argument0 = uVar6;
          }
          game_83c510d4((*(uchar (*)[8])(native_locals+0)),puVar3,1);
          (*h1_gui->api_914)(argument0,(*(uint *)(native_locals+8)),(uint)(*(uchar (*)[8])(native_locals+0)),param_7,param_9);
          argument0 = (uint)(short)iVar4;
        }
        uVar5 = uVar5 + 1;
      }
      uVar5 = uVar5 & 0xffff;
    }
  }
  return uVar2;
}
