#include "recovered.h"

uint game_83c48244(short param_1,short param_2,short param_3,short param_4,short param_5,uint param_6
                 ,uchar param_7,uchar param_8,uint param_9,char param_10)

{
  _Alignas(16) byte native_locals[96];
  ushort uVar1;
  char *argument2;
  int iVar2;
  undefined2 extraout_var;
  int iVar3;
  uint uVar4;
  uint argument1;
  int iVar5;
  int iVar6;






  (*(uint *)(native_locals+32)) = (uint)param_8;
  (*(uint *)(native_locals+28)) = (uint)param_7;
  (*(int *)(native_locals+24)) = (int)param_3;
  iVar5 = (int)param_1;
  iVar6 = (int)param_2;
  uVar4 = 0;
  if (param_5 != 0) {
    argument2 = (char *)game_83c484f4(param_5);
    uVar4 = 0;
    if (argument2 != (char *)0x0) {
      iVar2 = game_83c50d94(argument2);
      argument1 = (iVar6 + 0x10) * 0x10000 >> 0x10;
      (*h1_gui->api_914)((int)((iVar5 + (iVar2 * -6 + 100U >> 1)) * 0x10000) >> 0x10,argument1,
                         (uint)argument2,param_6,1);
      uVar1 = game_83c48e28(param_5);
      uVar4 = 0;
      if (CONCAT22(extraout_var,uVar1) != 0xffff) {
        iVar2 = (argument1 + 0x1d) * 0x10000;
        resource_draw(CONCAT22(extraout_var,uVar1),(short)((uint)((iVar5 + 0x1a) * 0x10000) >> 0x10),
                     (short)((uint)iVar2 >> 0x10),0x2f,0x2f,0,0x2f,param_6,1);
        if (param_10 != '\0') {
          game_83c510ac((*(uchar (*)[16])(native_locals+0)),'\0',10);
          game_83c51088((char *)(*(uchar (*)[16])(native_locals+0)),&DAT_83c6c4d4);
          game_83c510ac((*(uchar (*)[8])(native_locals+16)),'\0',5);
          (*h1_gui->api_880)(param_9 & 0xffff,(uint)(*(uchar (*)[8])(native_locals+16)),10);
          game_83c676b0((char *)(*(uchar (*)[16])(native_locals+0)),(char *)(*(uchar (*)[8])(native_locals+16)));
          iVar3 = game_83c50d94((char *)(*(uchar (*)[16])(native_locals+0)));
          (*h1_gui->api_914)((int)((iVar5 + (iVar3 * -6 + 100U >> 1)) * 0x10000) >> 0x10,
                             ((iVar2 >> 0x10) + 0x37) * 0x10000 >> 0x10,(uint)(*(uchar (*)[16])(native_locals+0)),param_6,1);
        }
        uVar4 = game_83c4bc34('\x01',param_5,param_6,(short)((uint)((iVar5 + 100) * 0x10000) >> 0x10)
                             ,(short)((uint)((iVar6 + 10) * 0x10000) >> 0x10),
                             (short)((uint)((iVar5 + (*(int *)(native_locals+24))) * 0x10000) >> 0x10),
                             (short)((uint)((iVar6 + param_4 + -10) * 0x10000) >> 0x10),'\0',
                             (char)(*(uint *)(native_locals+28)),(uchar)(*(uint *)(native_locals+32)));
      }
    }
  }
  return uVar4;
}
