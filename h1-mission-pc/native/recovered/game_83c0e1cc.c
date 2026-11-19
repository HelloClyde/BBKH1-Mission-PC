#include "recovered.h"

uint game_83c0e1cc(void)

{
  _Alignas(16) byte native_locals[64];
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  short sVar9;
  short sVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;




  uVar1 = game_83c67e00();
  uVar13 = 0;
  uVar11 = 5;
  iVar2 = game_83c67de0((int)uVar1 % 5);
  iVar12 = 10;
  do {
    iVar4 = iVar12 * 0x10 + uVar11 * 0x15;
    if (((((&DAT_83caa9b0)[iVar4 * 4] == 0) || ((&DAT_83caa9c8)[iVar4 * 4] == 0)) ||
        (iVar3 = game_83c67de0((int)(short)DAT_83cc66ce - (int)(short)(&DAT_83caa9f0)[iVar4 * 4]),
        iVar3 < 0x781)) ||
       (iVar4 = game_83c67de0((int)(short)DAT_83cc66d0 - (int)(short)(&DAT_83caa9f2)[iVar4 * 4]),
       iVar4 < 0x441)) goto LAB_83c0e270;
    iVar3 = 0;
    iVar4 = 0;
    if (7 < DAT_83cc66a8) goto LAB_83c0e348;
                    /* WARNING: Switch is manually overridden */
    switch((uint)(&PTR_case_0_83c6a4b0)[DAT_83cc66a8] & 0xfffffffe) {
    case 0x83c0e340:
      iVar3 = -0x1e0;
      break;
    case 0x83c0e524:
      iVar3 = -0x1e0;
      goto LAB_83c0e348;
    case 0x83c0e52c:
      iVar3 = -0x1e0;
    case 0x83c0e530:
      goto override_jmp_83c0e338_case_4;
    case 0x83c0e538:
      iVar3 = 0x1e0;
      goto override_jmp_83c0e338_case_4;
    case 0x83c0e540:
      iVar3 = 0x1e0;
      goto LAB_83c0e348;
    case 0x83c0e548:
      iVar3 = 0x1e0;
    }
    iVar4 = 0x110;
LAB_83c0e348:
    uVar8 = (uint)DAT_83cc66ce;
    uVar1 = (uint)DAT_83cc66d0;
    uVar5 = game_83c67e00();
    iVar6 = game_83c67de0((int)uVar5 % 10);
    uVar5 = game_83c67e00();
    iVar7 = game_83c67de0((int)uVar5 % 10);
    sVar9 = (short)((uint)((((int)((iVar3 + uVar8) * 0x10000) >> 0x10) + (iVar6 + -5) * 0x20) *
                          0x10000) >> 0x10);
    sVar10 = (short)((uint)((((int)((iVar4 + uVar1) * 0x10000) >> 0x10) + (iVar7 + -5) * 0x10) *
                           0x10000) >> 0x10);
    game_83c2c240(sVar9,sVar10,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
    uVar1 = game_83c2e5a0(0,0,(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
    if (uVar1 != 0) {
      iVar12 = iVar12 * 0x10 + uVar11 * 0x15;
      iVar4 = iVar12 * 8;
      (*(uint *)(native_locals+4)) = game_83c2dd50(*(short *)(&DAT_83caa9f4 + iVar4));
      if ((*(uint *)(native_locals+4)) != 0) {
        game_83c2c240((&DAT_83caa9f0)[iVar12 * 4],(&DAT_83caa9f2)[iVar12 * 4],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
        game_83c2dc40((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
        game_83c21d20(*(short *)(&DAT_83caa9ee + iVar4));
        (&DAT_83caa9f0)[iVar12 * 4] = sVar9;
        (&DAT_83caa9f2)[iVar12 * 4] = sVar10;
        game_83c2c240(sVar9,sVar10,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
        game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
        iVar12 = game_83c23ca0('\x06',(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(*(uint *)(native_locals+4)),(uint)(&DAT_83caa9dc + iVar4));
        *(short *)(&DAT_83caa9ee + iVar4) = (short)iVar12;
        uVar13 = uVar13 + 1 & 0xff;
        *(ushort *)(&DAT_83caa9f8 + iVar4) = (*(ushort *)(native_locals+2));
        (&DAT_83caa9e1)[iVar4] = 6;
        *(ushort *)(&DAT_83caa9f6 + iVar4) = (*(ushort *)(native_locals+0));
        if ((iVar2 + 1U & 0xff) <= uVar13) {
          return (uint)(*(ushort *)(native_locals+0));
        }
      }
    }
LAB_83c0e270:
    uVar1 = uVar11 + 1;
    uVar11 = uVar1 & 0xff;
    iVar12 = uVar11 << 1;
    if (0x31 < uVar11) {
      return uVar1;
    }
  } while( true );
override_jmp_83c0e338_case_4:
  iVar4 = -0x110;
  goto LAB_83c0e348;
}
