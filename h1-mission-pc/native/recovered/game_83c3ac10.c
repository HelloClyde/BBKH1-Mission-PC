#include "recovered.h"

uint game_83c3ac10(uint *param_1,int param_2,int *param_3)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  uint uVar2;
  uint uVar3;





  iVar1 = *param_3;
  *param_3 = iVar1 + 1;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+0)),(uchar *)(param_2 + iVar1 + 1),2);
  iVar1 = *param_3;
  *param_3 = iVar1 + 2;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+2)),(uchar *)(param_2 + iVar1 + 2),2);
  iVar1 = *param_3;
  *param_3 = iVar1 + 2;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+4)),(uchar *)(param_2 + iVar1 + 2),2);
  iVar1 = *param_3;
  *param_3 = iVar1 + 2;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+6)),(uchar *)(param_2 + iVar1 + 2),2);
  *param_3 = *param_3 + 2;
  *param_1 = 0;
  if ((((*(ushort *)(native_locals+2)) == 0) && ((*(ushort *)(native_locals+4)) == 0)) && ((*(ushort *)(native_locals+6)) == 0)) {
    (&DAT_83cc8d74)[(uint)(*(ushort *)(native_locals+0)) * 8] = 0xff;
    return (uint)(*(ushort *)(native_locals+0)) * 8;
  }
  uVar3 = (uint)(*(ushort *)(native_locals+0));
  uVar2 = uVar3 * 8;
  if ((&DAT_83cc8d74)[uVar2] != '\0') {
    return uVar2;
  }
  uVar2 = (*h1_gui->api_860)(100);
  (&DAT_83cc8d70)[uVar3 * 2] = uVar2;
  if ((uchar *)(&DAT_83cc8d70)[(uint)(*(ushort *)(native_locals+0)) * 2] == (uchar *)0x0) {
    return uVar2;
  }
  game_83c510ac((uchar *)(&DAT_83cc8d70)[(uint)(*(ushort *)(native_locals+0)) * 2],'\0',100);
  if ((*(ushort *)(native_locals+2)) != 0) {
    uVar3 = game_83c3c2ac(&DAT_83cc8d70 + (uint)(*(ushort *)(native_locals+0)) * 2,0,(*(ushort *)(native_locals+2)));
    uVar2 = (uint)(*(ushort *)(native_locals+0));
    if (uVar3 == 1) {
      (&DAT_83cc8d74)[uVar2 * 8] = (&DAT_83cc8d74)[uVar2 * 8] + '\x01';
      goto LAB_83c3ad70;
    }
  }
  uVar2 = (uint)(*(ushort *)(native_locals+0));
LAB_83c3ad70:
  if ((*(ushort *)(native_locals+4)) != 0) {
    uVar2 = game_83c3c2ac(&DAT_83cc8d70 + uVar2 * 2,1,(*(ushort *)(native_locals+4)));
    if (uVar2 == 1) {
      uVar2 = (uint)(*(ushort *)(native_locals+0));
      (&DAT_83cc8d74)[uVar2 * 8] = (&DAT_83cc8d74)[uVar2 * 8] + '\x01';
    }
    else {
      uVar2 = (uint)(*(ushort *)(native_locals+0));
    }
  }
  if ((*(ushort *)(native_locals+6)) != 0) {
    uVar2 = game_83c3c2ac(&DAT_83cc8d70 + uVar2 * 2,2,(*(ushort *)(native_locals+6)));
    if (uVar2 == 1) {
      uVar2 = (uint)(*(ushort *)(native_locals+0));
      (&DAT_83cc8d74)[uVar2 * 8] = (&DAT_83cc8d74)[uVar2 * 8] + '\x01';
    }
    else {
      uVar2 = (uint)(*(ushort *)(native_locals+0));
    }
  }
  uVar2 = uVar2 * 8;
  uVar3 = uVar2;
  if ((&DAT_83cc8d74)[uVar2] == '\0') {
    uVar3 = 0xfffffffe;
    (&DAT_83cc8d74)[uVar2] = 0xfe;
  }
  return uVar3;
}
