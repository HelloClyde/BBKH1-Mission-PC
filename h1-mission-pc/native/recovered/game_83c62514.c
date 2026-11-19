#include "recovered.h"

ulonglong game_83c62514(uint param_1,uint param_2,uint param_3,uint param_4,uint param_5,uint param_6
                      ,uint param_7,uint param_8)

{
  _Alignas(16) byte native_locals[2008];
  ulonglong uVar1;







  game_83c6416c(param_1,param_2,(*(uint (*)[82])(native_locals+0)),6);
  game_83c6416c(param_3,param_4,(*(uint (*)[82])(native_locals+328)),6);
  game_83c654e8((int)(*(uint (*)[82])(native_locals+328)),(uint)(*(uint (*)[82])(native_locals+0)),(int)(*(int (*)[82])(native_locals+656)),6);
  game_83c6416c(DAT_83c783d8,DAT_83c783dc,(*(uint (*)[82])(native_locals+1640)),6);
  game_83c65048((*(int (*)[82])(native_locals+656)),(int *)(*(uint (*)[82])(native_locals+1640)),(*(int (*)[82])(native_locals+984)),6);
  game_83c64e5c((int)(*(int (*)[82])(native_locals+656)),(int)(*(int (*)[82])(native_locals+984)),(int)(*(int (*)[82])(native_locals+1312)),6);
  game_83c64070((*(int (*)[82])(native_locals+1312)),&param_7,6);
  uVar1 = game_83c62604(param_5,param_6,param_7,param_8);
  return uVar1;
}
