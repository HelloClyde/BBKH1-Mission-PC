#include "recovered.h"

uint game_83c33854(uint param_1)

{
  _Alignas(16) byte native_locals[56];
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uchar *puVar5;
  int iVar6;
  uint uVar7;



  uVar2 = (*h1_gui->api_934)(param_1,0x83c6be8c);
  uVar3 = 0;
  if (uVar2 != 0) {
    uVar3 = game_83c33c6c(uVar2);
    if (uVar3 == 0xffffffff) {
      (*h1_gui->api_924)(uVar2);
      uVar3 = 0;
    }
    else {
      uVar7 = 0;
      game_83c3b808(DAT_83c793e8);
      game_83c2c240(DAT_83cc66ce,DAT_83cc66d0,&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
      game_83c2afb0(DAT_83c793da,(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
      game_83c33f6c(uVar2,uVar3);
      (*h1_gui->api_924)(uVar2);
      iVar4 = 0;
      do {
        iVar4 = iVar4 * 8 + uVar7 * 7;
        iVar6 = iVar4 * 4;
        if ((&DAT_83cdc910)[iVar4 * 2] != 0) {
          uVar2 = game_83c2dd50(*(short *)(&DAT_83cdc92e + iVar6));
          if (uVar2 != 0) {
            game_83c2c240(*(short *)(&DAT_83cdc92a + iVar6),*(short *)(&DAT_83cdc92c + iVar6),
                         &(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
            game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
            iVar4 = game_83c23ca0('\x05',(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],uVar2,(uint)(&UNK_83cdc914 + iVar6))
            ;
            *(short *)(&UNK_83cdc928 + iVar6) = (short)iVar4;
          }
        }
        uVar7 = uVar7 + 1 & 0xffff;
        iVar4 = uVar7 << 1;
      } while (uVar7 < 0x14);
      uVar2 = 0;
      iVar4 = 0;
      do {
        iVar4 = iVar4 * 0x10 + uVar2 * 0x15;
        iVar6 = iVar4 * 8;
        if (((&DAT_83caa9b0)[iVar4 * 4] != 0) && ((&DAT_83caa9c8)[iVar4 * 4] != 0)) {
          uVar3 = game_83c2dd50(*(short *)(&DAT_83caa9f4 + iVar6));
          if (uVar3 != 0) {
            game_83c2c240((&DAT_83caa9f0)[iVar4 * 4],(&DAT_83caa9f2)[iVar4 * 4],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))
                        );
            game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
            iVar4 = game_83c23ca0('\x06',(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],uVar3,(uint)(&DAT_83caa9dc + iVar6))
            ;
            *(short *)(&DAT_83caa9ee + iVar6) = (short)iVar4;
          }
        }
        uVar2 = uVar2 + 1 & 0xffff;
        iVar4 = uVar2 << 1;
      } while (uVar2 < 0x32);
      if (DAT_83cc6654 == '\0') {
        uVar2 = 5;
      }
      else {
        uVar2 = 0x24;
      }
      uVar3 = 0;
      game_83c37b40(99,'\x01',uVar2);
      DAT_83c7944c = DAT_83c793a8;
      iVar4 = 0;
      do {
        uVar2 = 0;
        iVar6 = 0;
        do {
          uVar7 = (uint)(ushort)(&DAT_83caaa00)[(iVar6 + uVar2) * 4 + uVar3 * 0x54 + iVar4 * 0x40];
          if (uVar7 != 0) {
            puVar5 = (uchar *)game_83c1d918(uVar7);
            if (puVar5 != (uchar *)0x0) {
              game_83c510d4(&UNK_83caaa0c + iVar4 * 0x80 + uVar3 * 0xa8 + (iVar6 + uVar2) * 8,puVar5,
                           0x3c);
              resource_release((uint)(ushort)(&DAT_83caaa00)
                                         [(iVar6 + uVar2) * 4 + uVar3 * 0x54 + iVar4 * 0x40]);
            }
          }
          uVar2 = uVar2 + 1 & 0xffff;
          iVar6 = uVar2 << 3;
        } while (uVar2 < 4);
        uVar3 = uVar3 + 1 & 0xffff;
        iVar4 = uVar3 << 1;
      } while (uVar3 < 0x32);
      uVar2 = (uint)DAT_83cc66a2;
      uVar3 = 0;
      if (uVar2 != 0) {
        iVar4 = 0;
        do {
          iVar4 = iVar4 + uVar3;
          iVar6 = iVar4 * 8;
          uVar1 = (&DAT_83cc6824)[iVar4 * 4];
          if (uVar1 != 0) {
            (&DAT_83cc6829)[iVar6] = 0;
            (&DAT_83cc6828)[iVar6] = 0;
            (&DAT_83cc6826)[iVar4 * 4] = 0;
            (&DAT_83cc682a)[iVar6] = 0;
            puVar5 = (uchar *)game_83c1d918((uint)uVar1);
            if (puVar5 != (uchar *)0x0) {
              game_83c510d4(&DAT_83cc6830 + iVar6,puVar5,0x3c);
              resource_release((uint)(ushort)(&DAT_83cc6824)[iVar4 * 4]);
            }
            uVar2 = (uint)DAT_83cc66a2;
          }
          uVar3 = uVar3 + 1 & 0xffff;
          iVar4 = uVar3 << 3;
        } while (uVar3 < uVar2);
      }
      game_83c3469c();
      DAT_83c793b0 = 1;
      DAT_83c79452 = 0;
      uVar3 = 1;
    }
  }
  return uVar3;
}
