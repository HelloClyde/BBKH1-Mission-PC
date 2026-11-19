#include "recovered.h"

uint game_83c41bc0(uchar param_1,int param_2,int param_3,uchar param_4,int param_5,ushort param_6,
                 uchar param_7,uchar param_8,uchar param_9,uchar param_10,uchar param_11)

{
  _Alignas(16) byte native_locals[112];
  uint uVar1;
  undefined *puVar2;
  uchar *puVar3;








  (*(uint *)(native_locals+44)) = (uint)param_6;
  (*(uint *)(native_locals+32)) = (uint)param_11;
  if (*(int *)(param_3 + 4) < (int)((uint)*(ushort *)(param_5 + 0x1c) * 0x32)) {
    game_83c510ac((*(uchar (*)[24])(native_locals+0)),'\0',0x14);
    game_83c510ac((*(uchar (*)[8])(native_locals+24)),'\0',6);
    game_83c51088((char *)(*(uchar (*)[24])(native_locals+0)),&DAT_83c6c24c);
    (*h1_gui->api_880)((uint)*(ushort *)(param_5 + 0x1c) * 0x32,(uint)(*(uchar (*)[8])(native_locals+24)),10);
    game_83c676b0((char *)(*(uchar (*)[24])(native_locals+0)),(char *)(*(uchar (*)[8])(native_locals+24)));
    puVar3 = (*(uchar (*)[24])(native_locals+0));
LAB_83c41d78:
    game_83c13910((uint)puVar3,100,0);
    uVar1 = 0;
  }
  else {
    if (param_2 == 1) {
      if ((param_6 & 0xc000) == 0) {
        (*(ushort * *)(native_locals+36)) = game_83c50908(param_3,param_4);
        (*(uint *)(native_locals+40)) = game_83c50984(param_3,(uint)param_4);
        uVar1 = game_83c4b200((int)(*(ushort * *)(native_locals+36)),(*(uint *)(native_locals+40)));
        puVar3 = &DAT_83c6c20c;
        if (uVar1 != 0xffff) {
          uVar1 = game_83c41214(-0x7c33f040,100);
          if (uVar1 != 0) {
            (*(int * *)(native_locals+48)) = &DAT_83cc5920 + uVar1;
            puVar3 = (uchar *)game_83c1e0b0();
            *(*(int * *)(native_locals+48)) = (int)puVar3;
            if (puVar3 == (uchar *)0x0) {
              return 0;
            }
            game_83c510d4(puVar3,(uchar *)param_5,0x14);
            game_83c510d4((uchar *)(*(*(int * *)(native_locals+48)) + 0x14),(uchar *)(param_5 + 0x14),0x2c);
            game_83c41ebc(param_3,-0x7c33a6e0,uVar1,param_1);
            game_83c41270(-0x7c33f040,uVar1);
            game_83c492a0((int)(*(ushort * *)(native_locals+36)),(ushort)(*(uint *)(native_locals+40)),uVar1 & 0xffff | 0x8000);
            param_6 = (ushort)(*(uint *)(native_locals+44));
            goto LAB_83c41c5c;
          }
          puVar3 = &DAT_83c6c21c;
        }
        goto LAB_83c41d78;
      }
      game_83c41ebc(param_3,-0x7c33a6e0,(*(uint *)(native_locals+44)) & 0x3fff,param_1);
    }
    else {
LAB_83c41c5c:
      game_83c4ac74(param_3,param_6,(uint)param_4,1);
    }
    game_83c40e14(param_3,param_7,param_8,param_9,param_10,(char)(*(uint *)(native_locals+32)));
    *(uint *)(param_3 + 4) = *(int *)(param_3 + 4) + (uint)*(ushort *)(param_5 + 0x1c) * -0x32;
    puVar2 = &DAT_83c6c2fc;
    if (param_2 != 1) {
      puVar2 = &DAT_83c6c308;
    }
    game_83c13910((uint)puVar2,100,0);
    uVar1 = 1;
  }
  return uVar1;
}
