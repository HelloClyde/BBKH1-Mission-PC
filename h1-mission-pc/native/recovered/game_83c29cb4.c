#include "recovered.h"

uint game_83c29cb4(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;

  iVar2 = *(int *)(param_1 + 0x1c);
  if (*(byte *)(iVar2 + 0x3d) == 0) {
    trap(7);
  }
  if ((((uint)*(byte *)(param_1 + 0x12) % (uint)*(byte *)(iVar2 + 0x3d) == 0) &&
      (*(char *)(param_1 + 0x15) != '\0')) &&
     (*(undefined1 *)(param_1 + 0x15) = 0, *(char *)(param_1 + 0x13) != '\x03')) {
    if (*(char *)(param_1 + 0x1a) == '\x01') {
      if (*(char *)(iVar2 + 0xd) == '\x01') {
        if (*(char *)(iVar2 + 0xf) == '\x01') {
          uVar4 = 0;
          iVar2 = 0;
          do {
            iVar2 = iVar2 * 0x10 + uVar4 * 0x15;
            if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
              uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
              if ((((int)((int)*(short *)(param_1 + 2) - uVar1) <
                    (int)(short)(&DAT_83caa9f0)[iVar2 * 4]) &&
                  (((int)(short)(&DAT_83caa9f0)[iVar2 * 4] <
                    (int)((int)*(short *)(param_1 + 2) + uVar1) &&
                   (uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                   (int)((int)*(short *)(param_1 + 4) - uVar1) <
                   (int)(short)(&DAT_83caa9f2)[iVar2 * 4])))) &&
                 ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] <
                  (int)((int)*(short *)(param_1 + 4) + uVar1))) {
                game_83c2a84c(param_1,(ushort)uVar4);
              }
            }
            uVar4 = uVar4 + 1 & 0xffff;
            iVar2 = uVar4 << 1;
          } while (uVar4 < 0x32);
        }
        else if (*(char *)(iVar2 + 0xf) == '\x02') {
          uVar4 = 0;
          iVar2 = 0;
          do {
            iVar2 = iVar2 * 0x10 + uVar4 * 0x15;
            if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
              uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
              if (((int)((int)*(short *)(param_1 + 2) - uVar1) <
                   (int)(short)(&DAT_83caa9f0)[iVar2 * 4]) &&
                 ((((int)(short)(&DAT_83caa9f0)[iVar2 * 4] <
                    (int)((int)*(short *)(param_1 + 2) + uVar1) &&
                   (uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                   (int)((int)*(short *)(param_1 + 4) - uVar1) <
                   (int)(short)(&DAT_83caa9f2)[iVar2 * 4])) &&
                  ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] <
                   (int)((int)*(short *)(param_1 + 4) + uVar1))))) {
                game_83c2a84c(param_1,(ushort)uVar4);
              }
            }
            uVar4 = uVar4 + 1 & 0xffff;
            iVar2 = uVar4 << 1;
          } while (uVar4 < 0x32);
          uVar4 = 0;
          iVar2 = 0;
          do {
            iVar2 = iVar2 * 4 + uVar4 * -5;
            if (((&DAT_83cc6620)[iVar2 * 4] != 0) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
              uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
              if ((((int)((int)*(short *)(param_1 + 2) - uVar1) <
                    (int)(short)(&DAT_83cc66ce)[iVar2 * 4]) &&
                  (((int)(short)(&DAT_83cc66ce)[iVar2 * 4] <
                    (int)((int)*(short *)(param_1 + 2) + uVar1) &&
                   (uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                   (int)((int)*(short *)(param_1 + 4) - uVar1) <
                   (int)(short)(&DAT_83cc66d0)[iVar2 * 4])))) &&
                 ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] <
                  (int)((int)*(short *)(param_1 + 4) + uVar1))) {
                game_83c2a84c(param_1,(ushort)uVar4);
              }
            }
            uVar4 = uVar4 + 1 & 0xffff;
            iVar2 = uVar4 << 6;
          } while (uVar4 < 5);
        }
      }
      else if (*(char *)(iVar2 + 0xf) == '\x01') {
        uVar4 = 0;
        iVar2 = 0;
        do {
          iVar2 = iVar2 * 4 + uVar4 * -5;
          if (((&DAT_83cc6620)[iVar2 * 4] != 0) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
            uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
            if (((int)((int)*(short *)(param_1 + 2) - uVar1) <
                 (int)(short)(&DAT_83cc66ce)[iVar2 * 4]) &&
               ((((int)(short)(&DAT_83cc66ce)[iVar2 * 4] <
                  (int)((int)*(short *)(param_1 + 2) + uVar1) &&
                 (uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                 (int)((int)*(short *)(param_1 + 4) - uVar1) <
                 (int)(short)(&DAT_83cc66d0)[iVar2 * 4])) &&
                ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] <
                 (int)((int)*(short *)(param_1 + 4) + uVar1))))) {
              game_83c2a84c(param_1,(ushort)uVar4);
            }
          }
          uVar4 = uVar4 + 1 & 0xffff;
          iVar2 = uVar4 << 6;
        } while (uVar4 < 5);
      }
      else if (*(char *)(iVar2 + 0xf) == '\x04') {
        uVar4 = 0;
        iVar2 = 0;
        do {
          iVar2 = iVar2 * 4 + uVar4 * -5;
          iVar3 = (int)(short)(&DAT_83cc66ce)[iVar2 * 4];
          if (((*(short *)(*(int *)(param_1 + 0x20) + 0xae) != iVar3) ||
              (*(short *)(*(int *)(param_1 + 0x20) + 0xb0) != (&DAT_83cc66d0)[iVar2 * 4])) &&
             (((&DAT_83cc6620)[iVar2 * 4] != 0 && ((&DAT_83cc667a)[iVar2 * 4] != 0)))) {
            uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
            if ((((int)((int)*(short *)(param_1 + 2) - uVar1) < iVar3) &&
                (iVar3 < (int)((int)*(short *)(param_1 + 2) + uVar1))) &&
               ((uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                (int)((int)*(short *)(param_1 + 4) - uVar1) < (int)(short)(&DAT_83cc66d0)[iVar2 * 4]
                && ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] <
                    (int)((int)*(short *)(param_1 + 4) + uVar1))))) {
              game_83c2a84c(param_1,(ushort)uVar4);
            }
          }
          uVar4 = uVar4 + 1 & 0xffff;
          iVar2 = uVar4 << 6;
        } while (uVar4 < 5);
      }
    }
    else if (*(char *)(iVar2 + 0xd) == '\x01') {
      if (*(char *)(iVar2 + 0xf) == '\x01') {
        uVar4 = 0;
        iVar2 = 0;
        do {
          iVar2 = iVar2 * 4 + uVar4 * -5;
          if (((&DAT_83cc6620)[iVar2 * 4] != 0) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
            uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
            if (((int)((int)*(short *)(param_1 + 2) - uVar1) <
                 (int)(short)(&DAT_83cc66ce)[iVar2 * 4]) &&
               ((((int)(short)(&DAT_83cc66ce)[iVar2 * 4] <
                  (int)((int)*(short *)(param_1 + 2) + uVar1) &&
                 (uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                 (int)((int)*(short *)(param_1 + 4) - uVar1) <
                 (int)(short)(&DAT_83cc66d0)[iVar2 * 4])) &&
                ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] <
                 (int)((int)*(short *)(param_1 + 4) + uVar1))))) {
              game_83c2a84c(param_1,(ushort)uVar4);
            }
          }
          uVar4 = uVar4 + 1 & 0xffff;
          iVar2 = uVar4 << 6;
        } while (uVar4 < 5);
      }
      else if (*(char *)(iVar2 + 0xf) == '\x02') {
        uVar4 = 0;
        iVar2 = 0;
        do {
          iVar2 = iVar2 * 4 + uVar4 * -5;
          if (((&DAT_83cc6620)[iVar2 * 4] != 0) && ((&DAT_83cc667a)[iVar2 * 4] != 0)) {
            uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
            if ((((int)((int)*(short *)(param_1 + 2) - uVar1) <
                  (int)(short)(&DAT_83cc66ce)[iVar2 * 4]) &&
                (((int)(short)(&DAT_83cc66ce)[iVar2 * 4] <
                  (int)((int)*(short *)(param_1 + 2) + uVar1) &&
                 (uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                 (int)((int)*(short *)(param_1 + 4) - uVar1) <
                 (int)(short)(&DAT_83cc66d0)[iVar2 * 4])))) &&
               ((int)(short)(&DAT_83cc66d0)[iVar2 * 4] < (int)((int)*(short *)(param_1 + 4) + uVar1)
               )) {
              game_83c2a84c(param_1,(ushort)uVar4);
            }
          }
          uVar4 = uVar4 + 1 & 0xffff;
          iVar2 = uVar4 << 6;
        } while (uVar4 < 5);
        uVar4 = 0;
        iVar2 = 0;
        do {
          iVar2 = iVar2 * 0x10 + uVar4 * 0x15;
          if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
            uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
            if (((int)((int)*(short *)(param_1 + 2) - uVar1) <
                 (int)(short)(&DAT_83caa9f0)[iVar2 * 4]) &&
               ((((int)(short)(&DAT_83caa9f0)[iVar2 * 4] <
                  (int)((int)*(short *)(param_1 + 2) + uVar1) &&
                 (uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                 (int)((int)*(short *)(param_1 + 4) - uVar1) <
                 (int)(short)(&DAT_83caa9f2)[iVar2 * 4])) &&
                ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] <
                 (int)((int)*(short *)(param_1 + 4) + uVar1))))) {
              game_83c2a84c(param_1,(ushort)uVar4);
            }
          }
          uVar4 = uVar4 + 1 & 0xffff;
          iVar2 = uVar4 << 1;
        } while (uVar4 < 0x32);
      }
    }
    else if (*(char *)(iVar2 + 0xf) == '\x01') {
      uVar4 = 0;
      iVar2 = 0;
      do {
        iVar2 = iVar2 * 0x10 + uVar4 * 0x15;
        if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
          uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
          if ((((int)((int)*(short *)(param_1 + 2) - uVar1) < (int)(short)(&DAT_83caa9f0)[iVar2 * 4]
               ) && (((int)(short)(&DAT_83caa9f0)[iVar2 * 4] <
                      (int)((int)*(short *)(param_1 + 2) + uVar1) &&
                     (uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                     (int)((int)*(short *)(param_1 + 4) - uVar1) <
                     (int)(short)(&DAT_83caa9f2)[iVar2 * 4])))) &&
             ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] < (int)((int)*(short *)(param_1 + 4) + uVar1)))
          {
            game_83c2a84c(param_1,(ushort)uVar4);
          }
        }
        uVar4 = uVar4 + 1 & 0xffff;
        iVar2 = uVar4 << 1;
      } while (uVar4 < 0x32);
    }
    else {
      uVar4 = 0;
      if (*(char *)(iVar2 + 0xf) == '\x04') {
        iVar2 = 0;
        do {
          iVar2 = iVar2 * 0x10 + uVar4 * 0x15;
          iVar3 = (int)(short)(&DAT_83caa9f0)[iVar2 * 4];
          if ((((*(short *)(*(int *)(param_1 + 0x20) + 0x40) != iVar3) ||
               (*(short *)(*(int *)(param_1 + 0x20) + 0x42) != (&DAT_83caa9f2)[iVar2 * 4])) &&
              ((&DAT_83caa9b0)[iVar2 * 4] != 0)) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) {
            uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3a);
            if ((((int)((int)*(short *)(param_1 + 2) - uVar1) < iVar3) &&
                (iVar3 < (int)((int)*(short *)(param_1 + 2) + uVar1))) &&
               ((uVar1 = (uint)*(byte *)(*(int *)(param_1 + 0x1c) + 0x3b),
                (int)((int)*(short *)(param_1 + 4) - uVar1) < (int)(short)(&DAT_83caa9f2)[iVar2 * 4]
                && ((int)(short)(&DAT_83caa9f2)[iVar2 * 4] <
                    (int)((int)*(short *)(param_1 + 4) + uVar1))))) {
              game_83c2a84c(param_1,(ushort)uVar4);
            }
          }
          uVar4 = uVar4 + 1 & 0xffff;
          iVar2 = uVar4 << 1;
        } while (uVar4 < 0x32);
      }
    }
  }
  return 0;
}
