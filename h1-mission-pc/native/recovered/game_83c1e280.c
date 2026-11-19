#include "recovered.h"

int game_83c1e280(uint param_1,uint param_2,uint param_3,int *param_4)

{
  _Alignas(16) byte native_locals[104];
  bool bVar1;
  bool bVar2;
  bool bVar3;
  byte bVar4;
  short *argument0;
  short *argument0_00;
  uint argument1;
  uint argument1_00;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined *puVar8;
  int iVar9;
  byte bVar10;
  uint uVar11;









  (*(uint *)(native_locals+36)) = param_3 & 0xffff;
  argument0 = (short *)(*h1_gui->api_860)(100);
  if (argument0 != (short *)0x0) {
    argument0_00 = (short *)(*h1_gui->api_860)(100);
    if (argument0_00 != (short *)0x0) {
      argument1 = (*h1_gui->api_898)();
      if (argument1 != 0) {
        (*h1_gui->api_900)(0x16d0fe,argument1);
        (*h1_gui->api_8fc)(0,argument1);
        (*h1_gui->api_908)(0,argument1);
        argument1_00 = (*h1_gui->api_898)();
        if (argument1_00 == 0) {
          (*h1_gui->api_864)((uint)argument0);
          (*h1_gui->api_864)((uint)argument0_00);
          (*h1_gui->api_89c)(argument1);
          return 3;
        }
        (*(int *)(native_locals+44)) = 3;
        (*h1_gui->api_900)(0x16d0fe,argument1_00);
        bVar2 = true;
        bVar3 = true;
        (*h1_gui->api_8fc)(0,argument1_00);
        bVar10 = 0;
        (*h1_gui->api_908)(0,argument1_00);
        (*h1_gui->api_8a0)(argument1,0);
        (*(ushort *)(native_locals+34)) = 0;
        (*h1_gui->api_99c)(100);
        (*h1_gui->api_9a4)(0xc);
        (*h1_gui->api_9a0)(0xc);
        uVar5 = (*h1_gui->api_9c4)();
        DAT_83cc8d58 = (undefined2)uVar5;
        game_83c510d4(&DAT_83cc8d5a,&DAT_83cc6648,0xc);
        (*h1_gui->api_8a0)(argument1,0);
        (*h1_gui->api_8a0)(argument1_00,argument1);
        game_83c37b40(99,'\x01',0x14);
        uVar11 = (uint)DAT_83c793a8;
        resource_draw_blended(uVar11,0,0,0x1e0,0x110,0,0,argument1_00,0,0x28);
        game_83c37b40(99,'\x01',0x2a);
        uVar5 = (uint)DAT_83c793a8;
        resource_draw(uVar5,DAT_83c6ad34,DAT_83c6ad36,DAT_83c6ad38,DAT_83c6ad3a,0,0,argument1_00,0);
        (*h1_gui->api_914)((int)((DAT_83c6ad34 + 0x1e) * 0x10000) >> 0x10,
                           (int)((DAT_83c6ad36 + 10) * 0x10000) >> 0x10,0x83c6b860,argument1_00,1);
        (*h1_gui->api_8a0)(0,argument1_00);
        iVar6 = game_83c50d94(s_IamOnLine_83c6b870);
        game_83c510d4((uchar *)argument0_00,(uchar *)s_IamOnLine_83c6b870,iVar6);
        iVar6 = game_83c50d94(s_IamOnLine_83c6b870);
        game_83c510d4((uchar *)((int)argument0_00 + iVar6),&DAT_83cc8d5a,0xc);
        do {
          (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+0)) == 0x10) {
            if ((*(int *)(native_locals+4)) == 1) {
              bVar2 = false;
              bVar3 = false;
              (*(int *)(native_locals+44)) = 1;
            }
LAB_83c1e61c:
            game_83c15d58(&(*(int *)(native_locals+0)));
          }
          else {
            if ((*(int *)(native_locals+0)) != 0x144) {
              if ((*(int *)(native_locals+0)) == 0x1a0) {
                game_83c510ac((uchar *)argument0,'\0',100);
                (*h1_gui->api_9c0)((uint)&(*(ushort *)(native_locals+32)),(uint)argument0,100);
                if (*argument0 == -1) {
                  *argument0_00 = -2;
                  (*(uint *)(native_locals+40)) = (uint)(*(ushort *)(native_locals+32));
                  (*h1_gui->api_9bc)((uint)(*(ushort *)(native_locals+32)),0xc,(uint)argument0_00,100);
                  bVar2 = false;
                }
              }
              goto LAB_83c1e61c;
            }
            bVar1 = 0x20 < bVar10;
            bVar10 = bVar10 + 1;
            if (bVar1) {
              bVar10 = 0;
              (*h1_gui->api_9bc)(0xffff,0xc,(uint)argument0_00,100);
              goto LAB_83c1e61c;
            }
          }
        } while (bVar2);
        bVar10 = 0;
        bVar2 = false;
        if (bVar3) {
          do {
            (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
            bVar4 = bVar10;
            if ((*(int *)(native_locals+0)) == 0x1a0) {
              game_83c510ac((uchar *)argument0,'\0',100);
              (*h1_gui->api_9c0)((uint)&(*(ushort *)(native_locals+32)),(uint)argument0,100);
              if ((*(ushort *)(native_locals+32)) == (*(uint *)(native_locals+40))) {
                iVar6 = game_83c676f0((uchar *)argument0,(uchar *)s_GTSellerCancle_83c6b88c);
                if (iVar6 == 0) {
                  game_83c13910(0x83c6b930,100,0);
                  bVar3 = false;
                  (*(int *)(native_locals+44)) = 2;
                }
                game_83c510ac((uchar *)argument0_00,'\0',100);
                iVar6 = game_83c50d94(s_GoodsTradRequMsg_83c6b89c);
                game_83c510d4((uchar *)argument0_00,(uchar *)argument0,iVar6);
                iVar6 = game_83c676f0((uchar *)argument0_00,(uchar *)s_GoodsTradRequMsg_83c6b89c);
                if (iVar6 == 0) {
                  game_83c510ac((*(uchar (*)[16])(native_locals+16)),'\0',0xd);
                  iVar6 = game_83c50d94(s_GoodsTradRequMsg_83c6b89c);
                  game_83c510d4((*(uchar (*)[16])(native_locals+16)),(uchar *)((int)argument0 + iVar6),0xc);
                  iVar6 = game_83c50d94(s_GoodsTradRequMsg_83c6b89c);
                  game_83c510d4((uchar *)&(*(ushort *)(native_locals+34)),(uchar *)((int)argument0 + iVar6 + 0xc),2);
                  iVar6 = game_83c50d94(s_GoodsTradRequMsg_83c6b89c);
                  game_83c510d4((uchar *)param_4,(uchar *)((int)argument0 + iVar6 + 0xe),4);
                  game_83c510ac((uchar *)argument0_00,'\0',100);
                  game_83c51088((char *)argument0_00,s_GoodsTradRequMsgGet_83c6b91c);
                  (*h1_gui->api_9bc)((*(uint *)(native_locals+40)),0xc,(uint)argument0_00,100);
                }
                game_83c510ac((uchar *)argument0_00,'\0',100);
                iVar6 = game_83c50d94(s_GTRMD_83c6b8b0);
                game_83c510d4((uchar *)argument0_00,(uchar *)argument0,iVar6);
                iVar6 = game_83c676f0((uchar *)argument0_00,(uchar *)s_GTRMD_83c6b8b0);
                if (iVar6 == 0) {
                  if ((*(ushort *)(native_locals+34)) < 15000) {
                    iVar6 = game_83c50d94(s_GTRMD_83c6b8b0);
                    iVar9 = 0x58;
                  }
                  else {
                    (*(ushort *)(native_locals+34)) = (ushort)(*(uint *)(native_locals+36)) | (*(ushort *)(native_locals+34)) & 0xc000;
                    iVar6 = game_83c50d94(s_GTRMD_83c6b8b0);
                    iVar9 = 0x4c;
                  }
                  game_83c510d4((uchar *)param_2,(uchar *)((int)argument0 + iVar6),iVar9);
                  uVar7 = game_83c1ecc4(argument1,argument1_00,(*(uint *)(native_locals+40)),(uint)argument0,(*(ushort *)(native_locals+34)),
                                       param_2,*param_4,(uint)(*(uchar (*)[16])(native_locals+16)));
                  if (uVar7 == 0) {
                    game_83c510ac((uchar *)argument0_00,'\0',100);
                    game_83c51088((char *)argument0_00,s_GoodsTradRequAfrmMsgNO_83c6b904);
                    (*h1_gui->api_9bc)((*(uint *)(native_locals+40)),0xc,(uint)argument0_00,100);
                    bVar3 = false;
                    (*(int *)(native_locals+44)) = 1;
                  }
                  else if (DAT_83cc6624 < *param_4) {
                    game_83c510ac((uchar *)argument0_00,'\0',100);
                    game_83c51088((char *)argument0_00,&DAT_83c6b8e4);
                    (*h1_gui->api_9bc)((*(uint *)(native_locals+40)),0xc,(uint)argument0_00,100);
                    bVar3 = false;
                    game_83c13910(0x83c6b8ec,100,0);
                  }
                  else {
                    game_83c510ac((uchar *)argument0_00,'\0',100);
                    game_83c51088((char *)argument0_00,s_GoodsTradRequAfrmMsgOK_83c6b8b8);
                    (*h1_gui->api_9bc)((*(uint *)(native_locals+40)),0xc,(uint)argument0_00,100);
                    bVar2 = true;
                  }
                }
                iVar6 = game_83c676f0((uchar *)argument0,(uchar *)s_GTEnd_83c6b8d0);
                if (iVar6 == 0) {
                  puVar8 = &DAT_83c6b8d8;
                  (*(int *)(native_locals+44)) = 0;
                  goto LAB_83c1e7cc;
                }
                goto LAB_83c1e66c;
              }
            }
            else {
              if ((*(int *)(native_locals+0)) == 0x10) {
                if ((*(int *)(native_locals+4)) == 1) {
                  bVar3 = false;
                  (*(int *)(native_locals+44)) = 1;
                }
              }
              else if ((((*(int *)(native_locals+0)) == 0x144) && (bVar2)) && (bVar4 = bVar10 + 1, 99 < bVar10)) {
                puVar8 = &DAT_83c6b87c;
                (*(int *)(native_locals+44)) = 2;
LAB_83c1e7cc:
                bVar3 = false;
                game_83c13910((uint)puVar8,100,0);
                bVar4 = bVar10;
              }
LAB_83c1e66c:
              game_83c15d58(&(*(int *)(native_locals+0)));
              bVar10 = bVar4;
            }
          } while (bVar3);
        }
        (*h1_gui->api_89c)(argument1);
        (*h1_gui->api_89c)(argument1_00);
        (*h1_gui->api_864)((uint)argument0);
        (*h1_gui->api_864)((uint)argument0_00);
        if ((&DAT_83cc1080)[uVar5] != '\0') {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar5 * 0xc));
          (&DAT_83cc1080)[uVar5] = '\0';
        }
        if ((&DAT_83cc1080)[uVar11] != '\0') {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar11 * 0xc));
          (&DAT_83cc1080)[uVar11] = '\0';
        }
        return (*(int *)(native_locals+44)) * 0x10000 + (uint)(*(ushort *)(native_locals+34));
      }
      (*h1_gui->api_864)((uint)argument0);
      argument0 = argument0_00;
    }
    (*h1_gui->api_864)((uint)argument0);
  }
  return 3;
}
