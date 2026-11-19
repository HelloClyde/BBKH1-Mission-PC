#include "recovered.h"

uint game_83c40684(uchar param_1,uchar param_2,int param_3,int param_4,uchar param_5,int param_6,
                 ushort param_7,uchar param_8,uchar param_9,uchar param_10,uchar param_11,
                 uchar param_12)

{
  _Alignas(16) byte native_locals[120];
  uint uVar1;
  uchar *puVar2;
  undefined *puVar3;










  (*(uint *)(native_locals+32)) = (uint)param_9;
  (*(uint *)(native_locals+56)) = (uint)param_7;
  (*(uint *)(native_locals+36)) = (uint)param_10;
  (*(uint *)(native_locals+40)) = (uint)param_11;
  (*(uint *)(native_locals+44)) = (uint)param_12;
  if (*(int *)(param_4 + 4) < (int)((uint)*(ushort *)(param_6 + 0x1c) * 0x14)) {
    game_83c510ac((*(uchar (*)[24])(native_locals+0)),'\0',0x14);
    game_83c510ac((*(uchar (*)[8])(native_locals+24)),'\0',6);
    game_83c51088((char *)(*(uchar (*)[24])(native_locals+0)),&DAT_83c6c24c);
    (*h1_gui->api_880)((uint)*(ushort *)(param_6 + 0x1c) * 0x14,(uint)(*(uchar (*)[8])(native_locals+24)),10);
    game_83c676b0((char *)(*(uchar (*)[24])(native_locals+0)),(char *)(*(uchar (*)[8])(native_locals+24)));
    puVar2 = (*(uchar (*)[24])(native_locals+0));
  }
  else {
    if ((param_7 & 0xc000) != 0) {
      game_83c40960(param_4,param_3,-0x7c33a6e0,(*(uint *)(native_locals+56)) & 0x3fff,param_1,param_2);
LAB_83c40864:
      game_83c40e14(param_4,param_8,(char)(*(uint *)(native_locals+32)),(char)(*(uint *)(native_locals+36)),(char)(*(uint *)(native_locals+40)),(char)(*(uint *)(native_locals+44)));
      puVar3 = &DAT_83c6c234;
      *(uint *)(param_4 + 4) = *(int *)(param_4 + 4) + (uint)*(ushort *)(param_6 + 0x1c) * -0x14;
      if (param_3 != 1) {
        puVar3 = &DAT_83c6c240;
      }
      game_83c13910((uint)puVar3,100,0);
      return 1;
    }
    (*(ushort * *)(native_locals+48)) = game_83c50908(param_4,param_5);
    (*(uint *)(native_locals+52)) = game_83c50984(param_4,(uint)param_5);
    uVar1 = game_83c4b200((int)(*(ushort * *)(native_locals+48)),(*(uint *)(native_locals+52)));
    puVar2 = &DAT_83c6c20c;
    if (uVar1 != 0xffff) {
      uVar1 = game_83c41214(-0x7c33f040,100);
      if (uVar1 != 0) {
        puVar2 = (uchar *)game_83c1e0b0();
        (&DAT_83cc5920)[uVar1] = puVar2;
        if (puVar2 == (uchar *)0x0) {
          return 0;
        }
        game_83c510d4(puVar2,(uchar *)param_6,0x14);
        game_83c510d4((uchar *)((&DAT_83cc5920)[uVar1] + 0x14),(uchar *)(param_6 + 0x14),0x2c);
        game_83c40960(param_4,param_3,-0x7c33a6e0,uVar1,param_1,param_2);
        game_83c41270(-0x7c33f040,uVar1);
        game_83c492a0((int)(*(ushort * *)(native_locals+48)),(ushort)(*(uint *)(native_locals+52)),uVar1 & 0xffff | 0x4000);
        game_83c4ac74(param_4,(short)(*(uint *)(native_locals+56)),(uint)param_5,1);
        goto LAB_83c40864;
      }
      puVar2 = &DAT_83c6c21c;
    }
  }
  game_83c13910((uint)puVar2,100,0);
  return 0;
}
