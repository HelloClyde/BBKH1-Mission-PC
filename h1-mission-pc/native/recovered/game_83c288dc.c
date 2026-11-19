#include "recovered.h"

uint game_83c288dc(short *param_1)

{
  _Alignas(16) byte native_locals[40];
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;



  uVar5 = 0;
  if (*(char *)((int)param_1 + 0x15) != '\0') {
    *(undefined1 *)((int)param_1 + 0x15) = 0;
    bVar1 = *(byte *)(param_1 + 9);
    uVar5 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x38);
    if ((uint)bVar1 < uVar5 + 1) {
      if (uVar5 == 0) {
        trap(7);
      }
      param_1[1] = param_1[4] - (ushort)bVar1 * (short)(0x50 / uVar5);
      param_1[2] = (ushort)bVar1 * (short)(0x110 / *(byte *)(*(int *)(param_1 + 0xe) + 0x38)) +
                   param_1[5];
    }
    game_83c2c240(param_1[1],param_1[2],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
    game_83c21d20(*param_1);
    uVar5 = game_83c2dd50(*(short *)(*(int *)(param_1 + 0xe) + 0x44));
    iVar2 = game_83c23ca0('\x04',(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],uVar5,(uint)param_1);
    iVar4 = *(int *)(param_1 + 0xe);
    *param_1 = (short)iVar2;
    uVar5 = 0;
    if (*(byte *)(iVar4 + 0x38) + 1 == (uint)*(byte *)(param_1 + 9)) {
      if ((char)param_1[0xd] == '\x01') {
        if (*(char *)(iVar4 + 0xd) == '\x01') {
          if (*(char *)(iVar4 + 0xf) == '\x01') {
            uVar5 = 0;
            iVar2 = 0;
            do {
              iVar2 = iVar2 * 0x10 + uVar5 * 0x15;
              if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
                uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
                if (((int)((int)param_1[1] - uVar3) < (int)(short)(&DAT_83caa9f0)[iVar2 * 4]) &&
                   ((((int)(short)(&DAT_83caa9f0)[iVar2 * 4] < (int)((int)param_1[1] + uVar3) &&
                     (uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                     (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83caa9f2)[iVar2 * 4])) &&
                    ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))))) {
                  game_83c2a84c((int)param_1,(ushort)uVar5);
                }
              }
              uVar5 = uVar5 + 1 & 0xffff;
              iVar2 = uVar5 << 1;
            } while (uVar5 < 0x32);
            uVar5 = 0xfe;
          }
          else {
            uVar5 = 0xfe;
            if (*(char *)(iVar4 + 0xf) == '\x02') {
              uVar5 = 0;
              iVar2 = 0;
              do {
                iVar2 = iVar2 * 0x10 + uVar5 * 0x15;
                if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
                  uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
                  if ((((int)((int)param_1[1] - uVar3) < (int)(short)(&DAT_83caa9f0)[iVar2 * 4]) &&
                      (((int)(short)(&DAT_83caa9f0)[iVar2 * 4] < (int)((int)param_1[1] + uVar3) &&
                       (uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                       (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83caa9f2)[iVar2 * 4]))))
                     && ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))) {
                    game_83c2a84c((int)param_1,(ushort)uVar5);
                  }
                }
                uVar5 = uVar5 + 1 & 0xffff;
                iVar2 = uVar5 << 1;
              } while (uVar5 < 0x32);
              uVar5 = 0;
              iVar2 = 0;
              do {
                iVar2 = iVar2 * 4 + uVar5 * -5;
                if (((&DAT_83cc6620)[iVar2 * 4] != 0) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
                  uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
                  if (((int)((int)param_1[1] - uVar3) < (int)(short)(&DAT_83cc66ce)[iVar2 * 4]) &&
                     ((((int)(short)(&DAT_83cc66ce)[iVar2 * 4] < (int)((int)param_1[1] + uVar3) &&
                       (uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                       (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83cc66d0)[iVar2 * 4])) &&
                      ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))))) {
                    game_83c2a84c((int)param_1,(ushort)uVar5);
                  }
                }
                uVar5 = uVar5 + 1 & 0xffff;
                iVar2 = uVar5 << 6;
              } while (uVar5 < 5);
              uVar5 = 0xfe;
            }
          }
        }
        else if (*(char *)(iVar4 + 0xf) == '\x01') {
          uVar5 = 0;
          iVar2 = 0;
          do {
            iVar2 = iVar2 * 4 + uVar5 * -5;
            if (((&DAT_83cc6620)[iVar2 * 4] != 0) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
              uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
              if ((((int)((int)param_1[1] - uVar3) < (int)(short)(&DAT_83cc66ce)[iVar2 * 4]) &&
                  (((int)(short)(&DAT_83cc66ce)[iVar2 * 4] < (int)((int)param_1[1] + uVar3) &&
                   (uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                   (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83cc66d0)[iVar2 * 4])))) &&
                 ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))) {
                game_83c2a84c((int)param_1,(ushort)uVar5);
              }
            }
            uVar5 = uVar5 + 1 & 0xffff;
            iVar2 = uVar5 << 6;
          } while (uVar5 < 5);
          uVar5 = 0xfe;
        }
        else {
          uVar5 = 0xfe;
          if (*(char *)(iVar4 + 0xf) == '\x04') {
            uVar5 = 0;
            iVar2 = 0;
            do {
              iVar2 = iVar2 * 4 + uVar5 * -5;
              iVar4 = (int)(short)(&DAT_83cc66ce)[iVar2 * 4];
              if ((((*(short *)(*(int *)(param_1 + 0x10) + 0xae) != iVar4) ||
                   (*(short *)(*(int *)(param_1 + 0x10) + 0xb0) != (&DAT_83cc66d0)[iVar2 * 4])) &&
                  ((&DAT_83cc6620)[iVar2 * 4] != 0)) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
                uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
                if ((((int)((int)param_1[1] - uVar3) < iVar4) &&
                    (iVar4 < (int)((int)param_1[1] + uVar3))) &&
                   ((uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                    (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83cc66d0)[iVar2 * 4] &&
                    ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))))) {
                  game_83c2a84c((int)param_1,(ushort)uVar5);
                }
              }
              uVar5 = uVar5 + 1 & 0xffff;
              iVar2 = uVar5 << 6;
            } while (uVar5 < 5);
            uVar5 = 0xfe;
          }
        }
      }
      else if (*(char *)(iVar4 + 0xd) == '\x01') {
        if (*(char *)(iVar4 + 0xf) == '\x01') {
          uVar5 = 0;
          iVar2 = 0;
          do {
            iVar2 = iVar2 * 4 + uVar5 * -5;
            if (((&DAT_83cc6620)[iVar2 * 4] != 0) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
              uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
              if (((int)((int)param_1[1] - uVar3) < (int)(short)(&DAT_83cc66ce)[iVar2 * 4]) &&
                 ((((int)(short)(&DAT_83cc66ce)[iVar2 * 4] < (int)((int)param_1[1] + uVar3) &&
                   (uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                   (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83cc66d0)[iVar2 * 4])) &&
                  ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))))) {
                game_83c2a84c((int)param_1,(ushort)uVar5);
              }
            }
            uVar5 = uVar5 + 1 & 0xffff;
            iVar2 = uVar5 << 6;
          } while (uVar5 < 5);
          uVar5 = 0xfe;
        }
        else {
          uVar5 = 0xfe;
          if (*(char *)(iVar4 + 0xf) == '\x02') {
            uVar5 = 0;
            iVar2 = 0;
            do {
              iVar2 = iVar2 * 4 + uVar5 * -5;
              if (((&DAT_83cc6620)[iVar2 * 4] != 0) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
                uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
                if ((((int)((int)param_1[1] - uVar3) < (int)(short)(&DAT_83cc66ce)[iVar2 * 4]) &&
                    (((int)(short)(&DAT_83cc66ce)[iVar2 * 4] < (int)((int)param_1[1] + uVar3) &&
                     (uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                     (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83cc66d0)[iVar2 * 4])))) &&
                   ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))) {
                  game_83c2a84c((int)param_1,(ushort)uVar5);
                }
              }
              uVar5 = uVar5 + 1 & 0xffff;
              iVar2 = uVar5 << 6;
            } while (uVar5 < 5);
            uVar5 = 0;
            iVar2 = 0;
            do {
              iVar2 = iVar2 * 0x10 + uVar5 * 0x15;
              if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
                uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
                if (((int)((int)param_1[1] - uVar3) < (int)(short)(&DAT_83caa9f0)[iVar2 * 4]) &&
                   ((((int)(short)(&DAT_83caa9f0)[iVar2 * 4] < (int)((int)param_1[1] + uVar3) &&
                     (uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                     (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83caa9f2)[iVar2 * 4])) &&
                    ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))))) {
                  game_83c2a84c((int)param_1,(ushort)uVar5);
                }
              }
              uVar5 = uVar5 + 1 & 0xffff;
              iVar2 = uVar5 << 1;
            } while (uVar5 < 0x32);
            uVar5 = 0xfe;
          }
        }
      }
      else if (*(char *)(iVar4 + 0xf) == '\x01') {
        uVar5 = 0;
        iVar2 = 0;
        do {
          iVar2 = iVar2 * 0x10 + uVar5 * 0x15;
          if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
            uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
            if ((((int)((int)param_1[1] - uVar3) < (int)(short)(&DAT_83caa9f0)[iVar2 * 4]) &&
                (((int)(short)(&DAT_83caa9f0)[iVar2 * 4] < (int)((int)param_1[1] + uVar3) &&
                 (uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                 (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83caa9f2)[iVar2 * 4])))) &&
               ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))) {
              game_83c2a84c((int)param_1,(ushort)uVar5);
            }
          }
          uVar5 = uVar5 + 1 & 0xffff;
          iVar2 = uVar5 << 1;
        } while (uVar5 < 0x32);
        uVar5 = 0xfe;
      }
      else {
        uVar5 = 0;
        if (*(char *)(iVar4 + 0xf) == '\x04') {
          iVar2 = 0;
          do {
            iVar2 = iVar2 * 0x10 + uVar5 * 0x15;
            iVar4 = (int)(short)(&DAT_83caa9f0)[iVar2 * 4];
            if ((((*(short *)(*(int *)(param_1 + 0x10) + 0x40) != iVar4) ||
                 (*(short *)(*(int *)(param_1 + 0x10) + 0x42) != (&DAT_83caa9f2)[iVar2 * 4])) &&
                ((&DAT_83caa9b0)[iVar2 * 4] != 0)) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
              uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3a);
              if ((((int)((int)param_1[1] - uVar3) < iVar4) &&
                  (iVar4 < (int)((int)param_1[1] + uVar3))) &&
                 ((uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3b),
                  (int)((int)param_1[2] - uVar3) < (int)(short)(&DAT_83caa9f2)[iVar2 * 4] &&
                  ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] < (int)((int)param_1[2] + uVar3))))) {
                game_83c2a84c((int)param_1,(ushort)uVar5);
              }
            }
            uVar5 = uVar5 + 1 & 0xffff;
            iVar2 = uVar5 << 1;
          } while (uVar5 < 0x32);
          uVar5 = 0xfe;
        }
        else {
          uVar5 = 0xfe;
        }
      }
    }
  }
  return uVar5;
}
