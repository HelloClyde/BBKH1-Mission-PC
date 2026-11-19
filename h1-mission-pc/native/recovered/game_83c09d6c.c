#include "recovered.h"

uint game_83c09d6c(int param_1)

{
  _Alignas(16) byte native_locals[40];
  byte bVar1;
  int in_v0;
  byte *pbVar2;
  char *pcVar3;
  int iVar4;
  int in_t0;



  if ((ushort)(&DAT_83cc667e)[in_v0 * 4] < (ushort)(&DAT_83cc667c)[in_v0 * 4]) {
    (&DAT_83cc667e)[in_v0 * 4] = (&DAT_83cc667e)[in_v0 * 4] + 1;
  }
  else {
    (&DAT_83cc66c2)[in_v0 * 8] = 6;
  }
  iVar4 = (in_t0 * 4 + param_1 * -5) * 8;
  if (((&DAT_83cc66ca)[iVar4] & 0x10) != 0) {
    if ((char)(&DAT_83cc66cb)[iVar4] < '\x01') {
      (&DAT_83cc66cb)[iVar4] = 10;
      (&DAT_83cc66ca)[iVar4] = 1;
      (&DAT_83cc66a9)[iVar4] = 0;
      goto LAB_83c09e2c;
    }
    (&DAT_83cc66cb)[iVar4] = (&DAT_83cc66cb)[iVar4] + -1;
    goto switchD_83c09e60_caseD_0;
  }
LAB_83c09e2c:
  switch((&DAT_83cc66c2)[(in_t0 * 4 + param_1 * -5) * 8]) {
  case 0:
    goto switchD_83c09e60_caseD_0;
  case 1:
    iVar4 = (in_t0 * 4 + param_1 * -5) * 8;
    pbVar2 = &DAT_83cc66c8 + iVar4;
    if (*pbVar2 < 6) {
      *pbVar2 = *pbVar2 + 1;
    }
    else {
      (&DAT_83cc66c2)[iVar4] = 2;
      *pbVar2 = 0;
    }
    goto switchD_83c09e60_caseD_0;
  case 2:
    game_83c09fcc(param_1);
    break;
  case 3:
    game_83c0a508(param_1);
    break;
  case 4:
    game_83c0a70c(param_1);
    break;
  case 5:
    iVar4 = (in_t0 * 4 + param_1 * -5) * 8;
    pcVar3 = &DAT_83cc66a0 + iVar4;
    if (*pcVar3 == '\0') {
      if ((&DAT_83cc66a7)[iVar4] == '\x01') {
        *pcVar3 = '\x01';
      }
      else {
        *pcVar3 = '\x02';
      }
    }
    game_83c0a8b4((uchar)param_1);
    break;
  case 6:
    iVar4 = in_t0 * 4 + param_1 * -5;
    bVar1 = (&DAT_83cc66c8)[iVar4 * 8];
    if (5 < bVar1) {
      game_83c2c240((&DAT_83cc66ce)[iVar4 * 4],(&DAT_83cc66d0)[iVar4 * 4],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
      game_83c2dc40((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
      game_83c21d20(*(short *)(&UNK_83cc66cc + iVar4 * 8));
      DAT_83c79440 = 1;
      game_83c510ac((uchar *)(&DAT_83cc6620 + iVar4 * 4),'\0',0x7d8);
      return 1;
    }
    (&DAT_83cc66c8)[iVar4 * 8] = bVar1 + 1;
switchD_83c09e60_caseD_0:
  }
  return 1;
}
