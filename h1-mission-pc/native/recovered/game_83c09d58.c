#include "recovered.h"

uint game_83c09d58(uint param_1)

{
  _Alignas(16) byte native_locals[40];
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;



  uVar3 = param_1 & 0xff;
  if ((ushort)(&DAT_83cc667e)[uVar3 * 0x3ec] < (ushort)(&DAT_83cc667c)[uVar3 * 0x3ec]) {
    (&DAT_83cc667e)[uVar3 * 0x3ec] = (&DAT_83cc667e)[uVar3 * 0x3ec] + 1;
  }
  else {
    (&DAT_83cc66c2)[uVar3 * 0x7d8] = 6;
  }
  iVar5 = uVar3 * 0x7d8;
  if (((&DAT_83cc66ca)[iVar5] & 0x10) != 0) {
    if ((char)(&DAT_83cc66cb)[iVar5] < '\x01') {
      (&DAT_83cc66cb)[iVar5] = 10;
      (&DAT_83cc66ca)[iVar5] = 1;
      (&DAT_83cc66a9)[iVar5] = 0;
      goto LAB_83c09e2c;
    }
    (&DAT_83cc66cb)[iVar5] = (&DAT_83cc66cb)[iVar5] + -1;
    goto switchD_83c09e60_caseD_0;
  }
LAB_83c09e2c:
  switch((&DAT_83cc66c2)[uVar3 * 0x7d8]) {
  case 0:
    goto switchD_83c09e60_caseD_0;
  case 1:
    pbVar2 = &DAT_83cc66c8 + uVar3 * 0x7d8;
    if (*pbVar2 < 6) {
      *pbVar2 = *pbVar2 + 1;
    }
    else {
      (&DAT_83cc66c2)[uVar3 * 0x7d8] = 2;
      *pbVar2 = 0;
    }
    goto switchD_83c09e60_caseD_0;
  case 2:
    game_83c09fcc(uVar3);
    break;
  case 3:
    game_83c0a508(uVar3);
    break;
  case 4:
    game_83c0a70c(uVar3);
    break;
  case 5:
    pcVar4 = &DAT_83cc66a0 + uVar3 * 0x7d8;
    if (*pcVar4 == '\0') {
      if ((&DAT_83cc66a7)[uVar3 * 0x7d8] == '\x01') {
        *pcVar4 = '\x01';
      }
      else {
        *pcVar4 = '\x02';
      }
    }
    game_83c0a8b4((uchar)param_1);
    break;
  case 6:
    bVar1 = (&DAT_83cc66c8)[uVar3 * 0x7d8];
    if (5 < bVar1) {
      game_83c2c240((&DAT_83cc66ce)[uVar3 * 0x3ec],(&DAT_83cc66d0)[uVar3 * 0x3ec],&(*(ushort *)(native_locals+0)),
                   (*(ushort (*)[3])(native_locals+2)));
      game_83c2dc40((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
      game_83c21d20(*(short *)(&UNK_83cc66cc + uVar3 * 0x7d8));
      DAT_83c79440 = 1;
      game_83c510ac((uchar *)(&DAT_83cc6620 + uVar3 * 0x3ec),'\0',0x7d8);
      return 1;
    }
    (&DAT_83cc66c8)[uVar3 * 0x7d8] = bVar1 + 1;
switchD_83c09e60_caseD_0:
  }
  return 1;
}
