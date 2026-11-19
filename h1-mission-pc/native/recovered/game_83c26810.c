#include "recovered.h"

uint game_83c26810(short param_1,short param_2,int param_3,uchar param_4,uint param_5,uchar param_6,
                 uchar param_7,int param_8,uint param_9)

{
  _Alignas(16) byte native_locals[88];
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 uVar5;
  uint uVar6;








  if ((param_3 != 0) && (uVar6 = 0, param_8 != 0)) {
    iVar2 = 0;
    do {
      if ((&DAT_83c79fec)[(iVar2 + uVar6) * 2] == 0) {
        if (299 < uVar6) {
          return 0;
        }
        (*(int *)(native_locals+4)) = uVar6 * 4;
        iVar3 = uVar6 * 0x28;
        (*(uchar * *)(native_locals+16)) = &DAT_83c79fd0 + iVar3;
        (*(int *)(native_locals+12)) = iVar3;
        game_83c510ac((*(uchar * *)(native_locals+16)),'\0',0x28);
        *(short *)(&UNK_83c79fd8 + iVar3) = param_1;
        *(short *)(&UNK_83c79fda + iVar3) = param_2;
        *(short *)((*(uchar * *)(native_locals+16)) + 2) = param_1;
        *(short *)((*(uchar * *)(native_locals+16)) + 4) = param_2;
        *(short *)(&UNK_83c79fdc + iVar3) = param_1;
        *(short *)(&UNK_83c79fde + iVar3) = param_2;
        (&UNK_83c79fe0)[iVar3] = param_4;
        uVar4 = game_83c67e00();
        iVar2 = (*(int *)(native_locals+12));
        bVar1 = *(byte *)(param_3 + 0x40);
        (*(undefined1 * *)(native_locals+20)) = &UNK_83c79fe8 + (*(int *)(native_locals+12));
        if (bVar1 == 0) {
          trap(7);
        }
        (&UNK_83c79fe2)[iVar3] = 0;
        (&UNK_83c79fe4)[iVar3] = 0;
        (&UNK_83c79feb)[(*(int *)(native_locals+12))] = param_7;
        (&UNK_83c79fe3)[iVar3] = 1;
        (&UNK_83c79fea)[(*(int *)(native_locals+12))] = param_6;
        (&UNK_83c79fe6)[iVar3] = 0;
        *(int *)((int)&DAT_83c79fec + (*(int *)(native_locals+12))) = param_3;
        *(int *)((*(uchar * *)(native_locals+16)) + 0x20) = param_8;
        *(uint *)(&UNK_83c79ff4 + (*(int *)(native_locals+12))) = param_9;
        *(*(undefined1 * *)(native_locals+20)) = 0;
        (&UNK_83c79fe1)[iVar3] = (char)((int)uVar4 % (int)(uint)bVar1);
        bVar1 = *(byte *)(param_3 + 0x2c);
        if (bVar1 == 1) {
          *(short *)((*(uchar * *)(native_locals+16)) + 2) = param_1 + 0x50;
          *(short *)((*(uchar * *)(native_locals+16)) + 4) = param_2 + -0x110;
          *(short *)(&UNK_83c79fd8 + iVar3) = param_1 + 0x50;
          *(short *)(&UNK_83c79fdc + iVar3) = param_1;
          *(short *)(&UNK_83c79fda + iVar3) = param_2 + -0x110;
          *(short *)(&UNK_83c79fde + iVar3) = param_2;
          uVar4 = game_83c67e00();
          iVar2 = (*(byte *)(*(int *)((int)&DAT_83c79fec + iVar2) + 0x30) >> 1) + 1;
          if (iVar2 == 0) {
            trap(7);
          }
          (&UNK_83c79fe7)[iVar3] = (char)((int)uVar4 % iVar2);
        }
        else if ((bVar1 != 0) && (bVar1 < 5)) {
          if (*(char *)(param_3 + 0x2d) == '\x03') {
            uVar5 = 1;
          }
          else {
            uVar5 = 2;
          }
          (&UNK_83c79fd6)[((*(int *)(native_locals+4)) + uVar6) * 8] = uVar5;
        }
        game_83c2c240(param_1,param_2,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
        iVar2 = (*(int *)(native_locals+4)) + uVar6;
        uVar6 = game_83c2dd50(*(short *)((&DAT_83c79fec)[iVar2 * 2] + 0x44));
        if (uVar6 == 0) {
          return 0;
        }
        (*(undefined2 * *)(native_locals+24)) = (undefined2 *)(&DAT_83c79fd0 + iVar2 * 8);
        iVar2 = game_83c23ca0('\x04',(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),uVar6,(uint)(*(undefined2 * *)(native_locals+24)));
        *(*(undefined2 * *)(native_locals+24)) = (short)iVar2;
        game_83c26dcc((int)(*(undefined2 * *)(native_locals+24)));
        return 1;
      }
      uVar6 = uVar6 + 1 & 0xffff;
      iVar2 = uVar6 << 2;
    } while (uVar6 < 300);
  }
  return 0;
}
