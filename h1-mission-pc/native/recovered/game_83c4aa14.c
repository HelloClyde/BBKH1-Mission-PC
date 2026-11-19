#include "recovered.h"

uint game_83c4aa14(uint param_1,char param_2)

{
  byte bVar1;
  short sVar2;
  bool bVar3;
  char cVar4;
  char *pcVar5;
  byte *pbVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;

  uVar9 = param_1 & 0xff;
  uVar8 = 0xff;
  if (param_2 != -2) {
    pcVar5 = (char *)game_83c1dff4((uint)(ushort)(&DAT_83caa792)[uVar9 * 2]);
    uVar8 = 0xff;
    if (pcVar5 != (char *)0x0) {
      bVar3 = false;
      if (param_2 == '\x01') {
        uVar8 = uVar9;
        if (*pcVar5 == '\x04') {
          game_83c13910(0x83c6c544,0x32,0);
          return 0xff;
        }
        for (; uVar8 < 0x13; uVar8 = uVar8 + 1 & 0xff) {
          game_83c510d4((uchar *)(&DAT_83caa790 + uVar8 * 2),(uchar *)(&DAT_83caa794 + uVar8 * 2),4);
        }
        DAT_83caa7de = 0;
        DAT_83caa7dc = 0;
        bVar3 = true;
      }
      if (param_2 == '\0') {
        pbVar6 = (byte *)(&DAT_83caa790 + uVar9 * 2);
        bVar1 = *pbVar6;
        uVar8 = 0;
        if (bVar1 != 0) {
          do {
            uVar7 = game_83c49000((uint)(&DAT_83cc6620 + (uint)DAT_83c7943e * 0x3ec),
                                 (&DAT_83caa792)[uVar9 * 2],'\x01');
            if (uVar7 != 1) break;
            sVar2 = *(short *)pbVar6;
            *(short *)pbVar6 = sVar2 + -1;
            uVar7 = uVar9;
            if ((short)(sVar2 + -1) == 0) {
              while (uVar8 = uVar7, uVar8 < 0x13) {
                game_83c510d4((uchar *)(&DAT_83caa790 + uVar8 * 2),
                             (uchar *)(&DAT_83caa794 + uVar8 * 2),4);
                uVar7 = uVar8 + 1 & 0xff;
              }
              DAT_83caa7de = 0;
              DAT_83caa7dc = 0;
              bVar3 = true;
            }
            uVar8 = uVar8 + 1 & 0xff;
          } while (uVar8 < bVar1);
        }
      }
      uVar8 = 0;
      if (bVar3) {
        cVar4 = DAT_83c793f5 + -1;
        if ((DAT_83c793f5 == '\0') && (cVar4 = DAT_83c793f5, DAT_83c79458 != '\0')) {
          uVar8 = 1;
          DAT_83c79458 = DAT_83c79458 + -1;
        }
        else {
          DAT_83c793f5 = cVar4;
          uVar8 = 1;
        }
      }
    }
  }
  return uVar8;
}
