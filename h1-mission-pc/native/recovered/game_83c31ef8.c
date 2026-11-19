#include "recovered.h"

uint game_83c31ef8(ushort *param_1,uint param_2)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  ushort uVar6;

  uVar2 = game_83c3215c(*param_1,param_1[1] - 2,(int)param_1,(short *)param_2,'\x01');
  uVar3 = game_83c3215c(*param_1 - 1,param_1[1],(int)param_1,(short *)param_2,'\x02');
  uVar4 = game_83c3215c(*param_1 + 1,param_1[1],(int)param_1,(short *)param_2,'\x03');
  uVar5 = game_83c3215c(*param_1,param_1[1] + 2,(int)param_1,(short *)param_2,'\x04');
  uVar6 = param_1[1];
  uVar5 = uVar2 & 1 & uVar3 & uVar4 & uVar5;
  if ((uVar6 & 1) == 0) {
    uVar3 = game_83c3215c(*param_1,uVar6 - 1,(int)param_1,(short *)param_2,'\x05');
    uVar2 = game_83c3215c(*param_1 + 1,param_1[1] - 1,(int)param_1,(short *)param_2,'\x06');
    uVar2 = uVar5 & uVar3 & uVar2;
    uVar3 = game_83c3215c(*param_1,param_1[1] + 1,(int)param_1,(short *)param_2,'\a');
    uVar1 = param_1[1];
    uVar6 = *param_1 + 1;
  }
  else {
    uVar3 = game_83c3215c(*param_1 - 1,uVar6 - 1,(int)param_1,(short *)param_2,'\x05');
    uVar2 = game_83c3215c(*param_1,param_1[1] - 1,(int)param_1,(short *)param_2,'\x06');
    uVar2 = uVar5 & uVar3 & uVar2;
    uVar3 = game_83c3215c(*param_1 - 1,param_1[1] + 1,(int)param_1,(short *)param_2,'\a');
    uVar1 = param_1[1];
    uVar6 = *param_1;
  }
  uVar4 = game_83c3215c(uVar6,uVar1 + 1,(int)param_1,(short *)param_2,'\b');
  return uVar2 & uVar3 & uVar4;
}
