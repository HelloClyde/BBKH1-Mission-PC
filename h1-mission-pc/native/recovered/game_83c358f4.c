#include "recovered.h"

uint game_83c358f4(void)

{
  _Alignas(16) byte native_locals[72];
  bool bVar1;
  ushort uVar2;
  uint argument0;
  uint argument0_00;
  int iVar3;
  uint uVar4;
  int iVar5;
  short sVar6;
  uint uVar7;
  uint uVar8;
  ushort uVar9;
  ushort uVar10;




  game_83c136ac(0x50);
  game_83c37b40(99,'\x01',0x14);
  uVar7 = (uint)DAT_83c793a8;
  game_83c37b40(99,'\x01',0x38);
  uVar8 = (uint)DAT_83c793a8;
  argument0 = (*h1_gui->api_898)();
  uVar4 = 0;
  if (argument0 != 0) {
    argument0_00 = (*h1_gui->api_898)();
    uVar4 = 0;
    if (argument0_00 != 0) {
      bVar1 = true;
      uVar10 = 0;
      (*h1_gui->api_8a0)(argument0,0);
      resource_draw_blended(uVar7,0,0,0x1e0,0x110,0,0,argument0,0,0x28);
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 0x12) {
          iVar3 = 0x1c;
          iVar5 = (*(int *)(native_locals+4));
          if ((*(int *)(native_locals+4)) != 1) goto LAB_83c35a40;
LAB_83c35b7c:
          bVar1 = false;
        }
        else if ((*(int *)(native_locals+0)) < 0x13) {
          iVar3 = 2;
          iVar5 = (*(int *)(native_locals+0));
LAB_83c35a40:
          if (iVar5 == iVar3) goto LAB_83c35b7c;
        }
        else {
          uVar2 = uVar10 + 1;
          if ((*(int *)(native_locals+0)) == 0x144) {
            (*h1_gui->api_8a0)(argument0_00,argument0);
            uVar10 = uVar10 - 199;
            if (uVar2 < 200) {
              sVar6 = 0xeb - uVar2;
              uVar10 = 0;
              uVar9 = uVar2;
LAB_83c35c54:
              resource_draw(uVar8,0x58,sVar6,0x130,uVar9,0,uVar10,argument0_00,0);
            }
            else {
              if (uVar10 < 0xbb) {
                uVar9 = 200;
LAB_83c35c48:
                sVar6 = 0x23;
                goto LAB_83c35c54;
              }
              if (0x182 < uVar2) {
                uVar9 = 0x24b - uVar2;
                goto LAB_83c35c48;
              }
            }
            if (600 < uVar2) {
              (*(int *)(native_locals+0)) = 0x12;
              (*(int *)(native_locals+4)) = 1;
              (*h1_gui->api_858)(0x12,1,(*(uint *)(native_locals+8)));
            }
            (*h1_gui->api_8a0)(0,argument0_00);
            uVar10 = uVar2;
          }
        }
        game_83c15d58(&(*(int *)(native_locals+0)));
      } while (bVar1);
      (*h1_gui->api_89c)(argument0);
      (*h1_gui->api_89c)(argument0_00);
      if ((&DAT_83cc1080)[uVar7] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar7 * 0xc));
        (&DAT_83cc1080)[uVar7] = '\0';
      }
      if ((&DAT_83cc1080)[uVar8] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar8 * 0xc));
        (&DAT_83cc1080)[uVar8] = '\0';
      }
      resource_draw_blended(uVar7,0,0,0x1e0,0x110,0,0,0,0,0x28);
      uVar4 = game_83c11cf0(0x83c6bf40);
      if (uVar4 == 0) {
        (*(int *)(native_locals+0)) = 0x10;
        (*(int *)(native_locals+4)) = 1;
        uVar4 = (*h1_gui->api_858)(0x10,1,(*(uint *)(native_locals+8)));
      }
    }
  }
  return uVar4;
}
