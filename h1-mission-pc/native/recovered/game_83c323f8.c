#include "recovered.h"

uint game_83c323f8(ushort *param_1)

{
  ushort uVar1;
  uint uVar2;
  ushort uVar3;

  game_83c325c0(*param_1,param_1[1] - 2,(int)param_1,'\x01');
  game_83c325c0(*param_1 - 1,param_1[1],(int)param_1,'\x02');
  game_83c325c0(*param_1 + 1,param_1[1],(int)param_1,'\x03');
  game_83c325c0(*param_1,param_1[1] + 2,(int)param_1,'\x04');
  uVar3 = param_1[1];
  if ((uVar3 & 1) == 0) {
    game_83c325c0(*param_1,uVar3 - 1,(int)param_1,'\x05');
    game_83c325c0(*param_1 + 1,param_1[1] - 1,(int)param_1,'\x06');
    game_83c325c0(*param_1,param_1[1] + 1,(int)param_1,'\a');
    uVar1 = param_1[1];
    uVar3 = *param_1 + 1;
  }
  else {
    game_83c325c0(*param_1 - 1,uVar3 - 1,(int)param_1,'\x05');
    game_83c325c0(*param_1,param_1[1] - 1,(int)param_1,'\x06');
    game_83c325c0(*param_1 - 1,param_1[1] + 1,(int)param_1,'\a');
    uVar1 = param_1[1];
    uVar3 = *param_1;
  }
  uVar2 = game_83c325c0(uVar3,uVar1 + 1,(int)param_1,'\b');
  return uVar2;
}
