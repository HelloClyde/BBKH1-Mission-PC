#include "recovered.h"

uint game_83c1fc9c(ushort param_1,uint param_2,uint param_3)

{
  _Alignas(16) byte native_locals[96];
  bool bVar1;
  short *argument0;
  uint uVar2;
  ushort *argument2;
  uint uVar3;
  int iVar4;
  uint argument0_00;





  argument0 = (short *)(*h1_gui->api_860)(100);
  uVar2 = 3;
  if (argument0 != (short *)0x0) {
    argument2 = (ushort *)(*h1_gui->api_860)(100);
    if (argument2 == (ushort *)0x0) {
      (*h1_gui->api_864)((uint)argument0);
      uVar2 = 3;
    }
    else {
      uVar2 = 3;
      bVar1 = true;
      (*h1_gui->api_99c)(100);
      (*h1_gui->api_9a4)(0xc);
      (*(ushort (*)[4])(native_locals+32))[0] = 0;
      uVar3 = game_83c1ffac(argument0,argument2,(uint)(*(undefined1 (*)[16])(native_locals+16)),(*(ushort (*)[4])(native_locals+32)),param_2,param_1,
                           (uint *)param_3);
      argument0_00 = (uint)(*(ushort (*)[4])(native_locals+32))[0];
      if (uVar3 == 0xfe) {
        uVar2 = 1;
      }
      else if (uVar3 != 0xff) {
        do {
          (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+0)) == 0x1a0) {
            game_83c510ac((uchar *)argument0,'\0',100);
            (*h1_gui->api_9c0)((uint)(*(ushort (*)[4])(native_locals+32)),(uint)argument0,100);
            if ((*(ushort (*)[4])(native_locals+32))[0] == argument0_00) {
              iVar4 = game_83c676f0((uchar *)argument0,(uchar *)s_GoodsTradRequAfrmMsgOK_83c6b8b8);
              if (iVar4 == 0) {
                game_83c510ac((uchar *)argument2,'\0',100);
                game_83c51088((char *)argument2,s_GTEnd_83c6b8d0);
                (*h1_gui->api_9bc)(argument0_00,0xc,(uint)argument2,100);
                bVar1 = false;
                uVar2 = 0;
                game_83c13910(0x83c6b8d8,100,0);
              }
              iVar4 = game_83c676f0((uchar *)argument0,(uchar *)s_GoodsTradRequAfrmMsgNO_83c6b904);
              if (iVar4 == 0) {
                bVar1 = false;
                uVar2 = 2;
                game_83c13910(0x83c6b970,100,0);
              }
              iVar4 = game_83c676f0((uchar *)argument0,&DAT_83c6b8e4);
              if (iVar4 == 0) {
                bVar1 = false;
                game_83c13910(0x83c6b964,100,0);
              }
              goto LAB_83c1fdb0;
            }
          }
          else {
            if (((*(int *)(native_locals+0)) == 0x10) && ((*(int *)(native_locals+4)) == 1)) {
              game_83c510ac((uchar *)argument2,'\0',100);
              game_83c51088((char *)argument2,s_GTSellerCancle_83c6b88c);
              (*h1_gui->api_9bc)(argument0_00,0xc,(uint)argument2,100);
              bVar1 = false;
              uVar2 = 1;
            }
LAB_83c1fdb0:
            game_83c15d58(&(*(int *)(native_locals+0)));
          }
        } while (bVar1);
      }
      (*h1_gui->api_864)((uint)argument0);
      (*h1_gui->api_864)((uint)argument2);
    }
  }
  return uVar2;
}
