#include "recovered.h"

uint game_83c0f1d4(uchar param_1,short param_2,short param_3)

{
  _Alignas(16) byte native_locals[64];
  uint uVar1;
  uint uVar2;







  game_83c2c240(param_2,param_3,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
  game_83c2d0a0(param_1,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  (*(ushort *)(native_locals+2)) = param_3 + (*(ushort *)(native_locals+2));
  (*(ushort *)(native_locals+0)) = param_2 + (*(ushort *)(native_locals+0));
  game_83c2c240((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)) - 4,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
  uVar2 = 1;
  if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
    uVar2 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
    uVar2 = uVar2 & 1;
  }
  game_83c2c240((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)) + 4,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
  if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
    uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
    uVar2 = uVar2 & uVar1;
  }
  game_83c2c240((*(ushort *)(native_locals+0)) - 8,(*(ushort *)(native_locals+2)),&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
  if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
    uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
    uVar2 = uVar2 & uVar1;
  }
  game_83c2c240((*(ushort *)(native_locals+0)) + 8,(*(ushort *)(native_locals+2)),&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
  if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
    uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
    uVar2 = uVar2 & uVar1;
  }
  if (uVar2 != 0) {
    return 1;
  }
  if ((param_1 & 1) == 0) {
    game_83c2d138(param_1,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)),'\x01');
    (*(ushort *)(native_locals+2)) = param_3 + (*(ushort *)(native_locals+2));
    (*(ushort *)(native_locals+0)) = param_2 + (*(ushort *)(native_locals+0));
    game_83c2c240((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)) - 4,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    uVar2 = 1;
    if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
      uVar2 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
      uVar2 = uVar2 & 1;
    }
    game_83c2c240((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)) + 4,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
      uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
      uVar2 = uVar2 & uVar1;
    }
    game_83c2c240((*(ushort *)(native_locals+0)) - 8,(*(ushort *)(native_locals+2)),&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
      uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
      uVar2 = uVar2 & uVar1;
    }
    game_83c2c240((*(ushort *)(native_locals+0)) + 8,(*(ushort *)(native_locals+2)),&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
      uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
      uVar2 = uVar2 & uVar1;
    }
    if (uVar2 != 0) {
      return 2;
    }
    game_83c2d138(param_1,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)),'\x02');
    (*(ushort *)(native_locals+2)) = param_3 + (*(ushort *)(native_locals+2));
    (*(ushort *)(native_locals+0)) = param_2 + (*(ushort *)(native_locals+0));
    game_83c2c240((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)) - 4,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    uVar2 = 1;
    if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
      uVar2 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
      uVar2 = uVar2 & 1;
    }
    game_83c2c240((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)) + 4,&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
      uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
      uVar2 = uVar2 & uVar1;
    }
    game_83c2c240((*(ushort *)(native_locals+0)) - 8,(*(ushort *)(native_locals+2)),&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
      uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
      uVar2 = uVar2 & uVar1;
    }
    game_83c2c240((*(ushort *)(native_locals+0)) + 8,(*(ushort *)(native_locals+2)),&(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10)));
    if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+8))) || ((*(ushort *)(native_locals+6)) != (*(ushort (*)[3])(native_locals+10))[0])) {
      uVar1 = game_83c2e5a0((int)(short)(*(ushort *)(native_locals+4)),(int)(short)(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort (*)[3])(native_locals+10))[0]);
      uVar2 = uVar2 & uVar1;
    }
    uVar1 = 3;
  }
  else {
    if (param_1 == '\x03') {
      uVar2 = game_83c2e5a0(0,0,(*(ushort *)(native_locals+4)) - 1,(*(ushort *)(native_locals+6)));
      if (uVar2 != 0) {
        return 4;
      }
      (*(ushort *)(native_locals+6)) = (*(ushort *)(native_locals+6)) - 2;
    }
    else if (param_1 == '\x01') {
      uVar2 = game_83c2e5a0(0,0,(*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)) + 2);
      if (uVar2 != 0) {
        return 4;
      }
      (*(ushort *)(native_locals+4)) = (*(ushort *)(native_locals+4)) - 1;
    }
    else if (param_1 == '\x05') {
      uVar2 = game_83c2e5a0(0,0,(*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)) - 2);
      if (uVar2 != 0) {
        return 4;
      }
      (*(ushort *)(native_locals+4)) = (*(ushort *)(native_locals+4)) + 1;
    }
    else {
      if (param_1 != '\a') {
        return 0;
      }
      uVar2 = game_83c2e5a0(0,0,(*(ushort *)(native_locals+4)) + 1,(*(ushort *)(native_locals+6)));
      if (uVar2 != 0) {
        return 4;
      }
      (*(ushort *)(native_locals+6)) = (*(ushort *)(native_locals+6)) + 2;
    }
    uVar2 = game_83c2e5a0(0,0,(*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)));
    uVar1 = 5;
  }
  if (uVar2 == 0) {
    return 0;
  }
  return uVar1;
}
