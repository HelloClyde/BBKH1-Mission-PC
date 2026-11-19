#include "recovered.h"

uint game_83c27570(int param_1,short param_2,short param_3,uchar param_4,char param_5,int param_6)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  short sVar4;
  int iVar5;
  short sVar6;
  uint uVar7;
  uchar uVar8;

  uVar2 = (uint)param_4;
  if (param_5 == '\x01') {
    if (*(char *)(param_1 + 0xd) == '\x01') {
      if (*(char *)(param_1 + 0xf) == '\x01') {
        uVar7 = 0;
        do {
          if ((((&DAT_83caa9b0)[uVar7 * 0xd4] != 0) && ((&DAT_83caa9c8)[uVar7 * 0xd4] != 0)) &&
             (uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                   (uint)*(byte *)(param_1 + 0x36),
                                   (uint)*(byte *)(param_1 + 0x33) * (uint)*(byte *)(param_1 + 0x37)
                                   & 0xff,param_2,param_3,(&DAT_83caa9f0)[uVar7 * 0xd4],
                                   (&DAT_83caa9f2)[uVar7 * 0xd4]), uVar3 != 0)) {
            game_83c26810((&DAT_83caa9f0)[uVar7 * 0xd4],(&DAT_83caa9f2)[uVar7 * 0xd4],param_1,param_4
                         ,0,'\x01','\x02',param_6,(uint)(&DAT_83caa9b0 + uVar7 * 0xd4));
          }
          uVar7 = uVar7 + 1 & 0xffff;
        } while (uVar7 < 0x32);
        return 0;
      }
      if (*(char *)(param_1 + 0xf) != '\x02') {
        return 0;
      }
      uVar7 = 0;
      iVar5 = 0;
      do {
        iVar5 = iVar5 * 0x10 + uVar7 * 0x15;
        if ((((&DAT_83caa9b0)[iVar5 * 4] != 0) && ((&DAT_83caa9c8)[iVar5 * 4] != 0)) &&
           (uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                 (uint)*(byte *)(param_1 + 0x36),
                                 (uint)*(byte *)(param_1 + 0x33) * (uint)*(byte *)(param_1 + 0x37) &
                                 0xff,param_2,param_3,(&DAT_83caa9f0)[iVar5 * 4],
                                 (&DAT_83caa9f2)[iVar5 * 4]), uVar3 != 0)) {
          game_83c26810((&DAT_83caa9f0)[iVar5 * 4],(&DAT_83caa9f2)[iVar5 * 4],param_1,param_4,0,
                       '\x01','\x02',param_6,(uint)(&DAT_83caa9b0 + iVar5 * 4));
        }
        uVar7 = uVar7 + 1 & 0xffff;
        iVar5 = uVar7 << 1;
      } while (uVar7 < 0x32);
      uVar7 = 0;
      iVar5 = 0;
      do {
        iVar5 = iVar5 * 4 + uVar7 * -5;
        if (((&DAT_83cc6620)[iVar5 * 4] != 0) && ((&DAT_83cc667a)[iVar5 * 4] != 0)) {
          if (((&DAT_83cc66ce)[iVar5 * 4] != param_2) ||
             (sVar4 = param_2, sVar6 = param_3, (&DAT_83cc66d0)[iVar5 * 4] != param_3)) {
            uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                 (uint)*(byte *)(param_1 + 0x36),
                                 (uint)*(byte *)(param_1 + 0x33) * (uint)*(byte *)(param_1 + 0x37) &
                                 0xff,param_2,param_3,(&DAT_83cc66ce)[iVar5 * 4],
                                 (&DAT_83cc66d0)[iVar5 * 4]);
            if (uVar3 == 0) goto LAB_83c27ec8;
            sVar4 = (&DAT_83cc66ce)[iVar5 * 4];
            sVar6 = (&DAT_83cc66d0)[iVar5 * 4];
          }
          game_83c26810(sVar4,sVar6,param_1,param_4,0,'\x01','\x01',param_6,
                       (uint)(&DAT_83cc6620 + iVar5 * 4));
        }
LAB_83c27ec8:
        uVar7 = uVar7 + 1 & 0xffff;
        iVar5 = uVar7 << 6;
        if (4 < uVar7) {
          return 0;
        }
      } while( true );
    }
    bVar1 = *(byte *)(param_1 + 0xf);
    if (bVar1 != 3) {
      if (3 < bVar1) {
        if (bVar1 != 4) {
          return 0;
        }
        uVar7 = 0;
        do {
          if (((&DAT_83cc6620)[uVar7 * 0x3ec] != 0) && ((&DAT_83cc667a)[uVar7 * 0x3ec] != 0)) {
            if ((((&DAT_83cc66ce)[uVar7 * 0x3ec] != param_2) ||
                ((&DAT_83cc66d0)[uVar7 * 0x3ec] != param_3)) &&
               ((uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                      (uint)*(byte *)(param_1 + 0x36),
                                      (uint)*(byte *)(param_1 + 0x33) *
                                      (uint)*(byte *)(param_1 + 0x37) & 0xff,param_2,param_3,
                                      (&DAT_83cc66ce)[uVar7 * 0x3ec],(&DAT_83cc66d0)[uVar7 * 0x3ec])
                , uVar3 != 0 &&
                (game_83c26810((&DAT_83cc66ce)[uVar7 * 0x3ec],(&DAT_83cc66d0)[uVar7 * 0x3ec],param_1,
                              param_4,0,'\x01','\x01',param_6,(uint)(&DAT_83cc6620 + uVar7 * 0x3ec))
                , *(byte *)(param_1 + 0x32) < 2)))) {
              return 1;
            }
          }
          uVar7 = uVar7 + 1 & 0xffff;
          if (4 < uVar7) {
            return 0;
          }
        } while( true );
      }
      if (bVar1 != 1) {
        return 0;
      }
      uVar7 = 0;
      iVar5 = 0;
      do {
        iVar5 = iVar5 * 4 + uVar7 * -5;
        if (((&DAT_83cc6620)[iVar5 * 4] != 0) && ((&DAT_83cc667a)[iVar5 * 4] != 0)) {
          if (((&DAT_83cc66ce)[iVar5 * 4] != param_2) ||
             (sVar4 = param_2, sVar6 = param_3, (&DAT_83cc66d0)[iVar5 * 4] != param_3)) {
            uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                 (uint)*(byte *)(param_1 + 0x36),
                                 (uint)*(byte *)(param_1 + 0x33) * (uint)*(byte *)(param_1 + 0x37) &
                                 0xff,param_2,param_3,(&DAT_83cc66ce)[iVar5 * 4],
                                 (&DAT_83cc66d0)[iVar5 * 4]);
            if (uVar3 == 0) goto LAB_83c27bec;
            sVar4 = (&DAT_83cc66ce)[iVar5 * 4];
            sVar6 = (&DAT_83cc66d0)[iVar5 * 4];
          }
          game_83c26810(sVar4,sVar6,param_1,param_4,0,'\x01','\x01',param_6,
                       (uint)(&DAT_83cc6620 + iVar5 * 4));
        }
LAB_83c27bec:
        uVar7 = uVar7 + 1 & 0xffff;
        iVar5 = uVar7 << 6;
        if (4 < uVar7) {
          return 0;
        }
      } while( true );
    }
    sVar4 = *(short *)(param_6 + 0xae);
    sVar6 = *(short *)(param_6 + 0xb0);
    uVar8 = '\x01';
  }
  else {
    if (*(char *)(param_1 + 0xd) == '\x01') {
      if (*(char *)(param_1 + 0xf) == '\x01') {
        uVar7 = 0;
        do {
          if ((((&DAT_83cc6620)[uVar7 * 0x3ec] != 0) && ((&DAT_83cc667a)[uVar7 * 0x3ec] != 0)) &&
             (uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                   (uint)*(byte *)(param_1 + 0x36),
                                   (uint)*(byte *)(param_1 + 0x33) * (uint)*(byte *)(param_1 + 0x37)
                                   & 0xff,param_2,param_3,(&DAT_83cc66ce)[uVar7 * 0x3ec],
                                   (&DAT_83cc66d0)[uVar7 * 0x3ec]), uVar3 != 0)) {
            game_83c26810((&DAT_83cc66ce)[uVar7 * 0x3ec],(&DAT_83cc66d0)[uVar7 * 0x3ec],param_1,
                         param_4,0,param_5,'\x01',param_6,(uint)(&DAT_83cc6620 + uVar7 * 0x3ec));
          }
          uVar7 = uVar7 + 1 & 0xffff;
        } while (uVar7 < 5);
        return 0;
      }
      if (*(char *)(param_1 + 0xf) != '\x02') {
        return 0;
      }
      uVar7 = 0;
      iVar5 = 0;
      do {
        iVar5 = iVar5 * 4 + uVar7 * -5;
        if ((((&DAT_83cc6620)[iVar5 * 4] != 0) && ((&DAT_83cc667a)[iVar5 * 4] != 0)) &&
           (uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                 (uint)*(byte *)(param_1 + 0x36),
                                 (uint)*(byte *)(param_1 + 0x33) * (uint)*(byte *)(param_1 + 0x37) &
                                 0xff,param_2,param_3,(&DAT_83cc66ce)[iVar5 * 4],
                                 (&DAT_83cc66d0)[iVar5 * 4]), uVar3 != 0)) {
          game_83c26810((&DAT_83cc66ce)[iVar5 * 4],(&DAT_83cc66d0)[iVar5 * 4],param_1,param_4,0,
                       param_5,'\x01',param_6,(uint)(&DAT_83cc6620 + iVar5 * 4));
        }
        uVar7 = uVar7 + 1 & 0xffff;
        iVar5 = uVar7 << 6;
      } while (uVar7 < 5);
      uVar7 = 0;
      iVar5 = 0;
      do {
        iVar5 = iVar5 * 0x10 + uVar7 * 0x15;
        if (((&DAT_83caa9b0)[iVar5 * 4] != 0) && ((&DAT_83caa9c8)[iVar5 * 4] != 0)) {
          if (((&DAT_83caa9f0)[iVar5 * 4] != param_2) ||
             (sVar4 = param_2, sVar6 = param_3, (&DAT_83caa9f2)[iVar5 * 4] != param_3)) {
            uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                 (uint)*(byte *)(param_1 + 0x36),
                                 (uint)*(byte *)(param_1 + 0x33) * (uint)*(byte *)(param_1 + 0x37) &
                                 0xff,param_2,param_3,(&DAT_83caa9f0)[iVar5 * 4],
                                 (&DAT_83caa9f2)[iVar5 * 4]);
            if (uVar3 == 0) goto LAB_83c27924;
            sVar4 = (&DAT_83caa9f0)[iVar5 * 4];
            sVar6 = (&DAT_83caa9f2)[iVar5 * 4];
          }
          game_83c26810(sVar4,sVar6,param_1,param_4,0,param_5,'\x02',param_6,
                       (uint)(&DAT_83caa9b0 + iVar5 * 4));
        }
LAB_83c27924:
        uVar7 = uVar7 + 1 & 0xffff;
        iVar5 = uVar7 << 1;
        if (0x31 < uVar7) {
          return 0;
        }
      } while( true );
    }
    bVar1 = *(byte *)(param_1 + 0xf);
    if (bVar1 != 3) {
      if (3 < bVar1) {
        if (bVar1 != 4) {
          return 0;
        }
        uVar7 = 0;
        while( true ) {
          if ((((((&DAT_83caa9f0)[uVar7 * 0xd4] != param_2) ||
                ((&DAT_83caa9f2)[uVar7 * 0xd4] != param_3)) && ((&DAT_83caa9b0)[uVar7 * 0xd4] != 0))
              && (((&DAT_83caa9c8)[uVar7 * 0xd4] != 0 &&
                  (uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                        (uint)*(byte *)(param_1 + 0x36),
                                        (uint)*(byte *)(param_1 + 0x33) *
                                        (uint)*(byte *)(param_1 + 0x37) & 0xff,param_2,param_3,
                                        (&DAT_83caa9f0)[uVar7 * 0xd4],(&DAT_83caa9f2)[uVar7 * 0xd4])
                  , uVar3 != 0)))) &&
             (game_83c26810((&DAT_83caa9f0)[uVar7 * 0xd4],(&DAT_83caa9f2)[uVar7 * 0xd4],param_1,
                           param_4,0,param_5,'\x02',param_6,(uint)(&DAT_83caa9b0 + uVar7 * 0xd4)),
             *(byte *)(param_1 + 0x32) < 2)) break;
          uVar7 = uVar7 + 1 & 0xffff;
          if (0x31 < uVar7) {
            return 0;
          }
        }
        return 1;
      }
      uVar7 = 0;
      if (bVar1 != 1) {
        return 0;
      }
      iVar5 = 0;
      do {
        iVar5 = iVar5 * 0x10 + uVar7 * 0x15;
        if (((&DAT_83caa9b0)[iVar5 * 4] != 0) && ((&DAT_83caa9c8)[iVar5 * 4] != 0)) {
          if (((&DAT_83caa9f0)[iVar5 * 4] != param_2) ||
             (sVar4 = param_2, sVar6 = param_3, (&DAT_83caa9f2)[iVar5 * 4] != param_3)) {
            uVar3 = game_83c28584(uVar2,(uint)*(byte *)(param_1 + 0x32),
                                 (uint)*(byte *)(param_1 + 0x36),
                                 (uint)*(byte *)(param_1 + 0x33) * (uint)*(byte *)(param_1 + 0x37) &
                                 0xff,param_2,param_3,(&DAT_83caa9f0)[iVar5 * 4],
                                 (&DAT_83caa9f2)[iVar5 * 4]);
            if (uVar3 == 0) goto LAB_83c2765c;
            sVar4 = (&DAT_83caa9f0)[iVar5 * 4];
            sVar6 = (&DAT_83caa9f2)[iVar5 * 4];
          }
          game_83c26810(sVar4,sVar6,param_1,param_4,0,param_5,'\x02',param_6,
                       (uint)(&DAT_83caa9b0 + iVar5 * 4));
        }
LAB_83c2765c:
        uVar7 = uVar7 + 1 & 0xffff;
        iVar5 = uVar7 << 1;
        if (0x31 < uVar7) {
          return 0;
        }
      } while( true );
    }
    sVar4 = *(short *)(param_6 + 0x40);
    sVar6 = *(short *)(param_6 + 0x42);
    uVar8 = '\x02';
  }
  game_83c26810(sVar4,sVar6,param_1,param_4,0,param_5,uVar8,param_6,param_6);
  return 0;
}
