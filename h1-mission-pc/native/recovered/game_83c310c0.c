#include "recovered.h"

uint game_83c310c0(int param_1,char param_2,short param_3,short param_4)

{
  _Alignas(16) byte native_locals[48];
  char cVar1;
  int in_v1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int in_t0;
  int in_t2;





  iVar2 = param_1 + in_v1 * 0x48;
  if ((((&DAT_83cc682a)[iVar2] != '\0') && ((&DAT_83cc6855)[iVar2] == '\x01')) && (param_2 != -1)) {
    (&DAT_83cc682a)[iVar2] = 0;
    (&DAT_83cc66a8)[param_1] = param_2;
  }
  iVar3 = (in_t2 * 4 + in_t0 * -5) * 8;
  iVar2 = iVar3 + (uint)(byte)(&DAT_83cc66a1)[iVar3] * 0x48;
  if (((&DAT_83cc682a)[iVar2] == '\0') || ((&DAT_83cc6855)[iVar2] != '\x02')) {
    iVar2 = (in_t2 * 4 + in_t0 * -5) * 8;
    uVar4 = 0;
    if ((char)(&DAT_83cc66a9)[iVar2] < '\v') {
      if (*(ushort *)(&DAT_83cc6670 + iVar2) / 0x14 < 7) {
        if ((int)(uint)(byte)(&DAT_83cc66ab)[iVar2] <
            (int)(6 - *(ushort *)(&DAT_83cc6670 + iVar2) / 0x14)) {
          (&DAT_83cc66ab)[iVar2] = (&DAT_83cc66ab)[iVar2] + 1;
          return 0;
        }
        (&DAT_83cc66ab)[iVar2] = 1;
      }
      iVar2 = (in_t2 * 4 + in_t0 * -5) * 8;
      if (((&DAT_83cc66ca)[iVar2] & 2) == 0) {
        (&DAT_83cc66ca)[iVar2] = 2;
        (&DAT_83cc66a9)[iVar2] = 3;
      }
      iVar2 = in_t2 - in_t0;
      if ((in_t0 == 0) && (iVar2 = in_t2, DAT_83cc66a8 != param_2)) {
        DAT_83cc66b2 = '\0';
      }
      iVar2 = iVar2 * 4 - in_t0;
      iVar3 = iVar2 * 8;
      (&DAT_83cc66a8)[iVar3] = param_2;
      if (in_t0 == 0) {
        DAT_83cc66b2 = DAT_83cc66b2 + '\x01';
      }
      cVar1 = (&DAT_83cc66a9)[iVar3];
      (&DAT_83cc66c0)[iVar3] = (&DAT_83cc66c0)[iVar3] + '\x01';
      (&DAT_83cc66b1)[iVar3] = 1;
      (&DAT_83cc66a9)[iVar3] = cVar1 + '\x01';
      if ('\n' < (char)(cVar1 + '\x01')) {
        (&DAT_83cc66a9)[iVar3] = 3;
        (&DAT_83cc66a0)[iVar3] = 0;
      }
      game_83c2c240((&DAT_83cc66ce)[iVar2 * 4],(&DAT_83cc66d0)[iVar2 * 4],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
      (&DAT_83cc66ce)[iVar2 * 4] = param_3;
      (&DAT_83cc66d0)[iVar2 * 4] = param_4;
      game_83c2c240(param_3,param_4,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
      if (((*(ushort *)(native_locals+4)) == (*(ushort *)(native_locals+0))) && ((*(ushort *)(native_locals+6)) == (*(ushort *)(native_locals+2)))) {
        uVar4 = 1;
      }
      else {
        game_83c2da90((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),0,'\x01');
        game_83c2dc40((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)));
        game_83c21d20(*(short *)(&UNK_83cc66cc + iVar3));
        uVar4 = game_83c2dd50((&DAT_83cc66d2)[iVar2 * 4]);
        iVar2 = game_83c23ca0('\x02',(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),uVar4,(uint)(&DAT_83cc66a8 + iVar3));
        *(short *)(&UNK_83cc66cc + iVar3) = (short)iVar2;
        game_83c2dbc4((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
        uVar4 = 1;
      }
    }
  }
  else {
    if (param_2 != -1) {
      (&DAT_83cc66a8)[iVar3] = param_2;
    }
    uVar4 = 0;
    (&DAT_83cc66ad)[iVar3] = (&DAT_83cc66a8)[iVar3] * '\t';
  }
  return uVar4;
}
