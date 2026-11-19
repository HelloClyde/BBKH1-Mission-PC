#include "recovered.h"

uint game_83c26af8(void)

{
  char cVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  undefined *puVar8;
  uint uVar9;

  uVar9 = 0;
  do {
    iVar4 = uVar9 * 0x28;
    puVar8 = &UNK_83c79fd4 + iVar4;
    if (((short *)(&DAT_83c79fec)[uVar9 * 10] != (short *)0x0) &&
       (*(short *)(&DAT_83c79fec)[uVar9 * 10] != 0)) {
      if ((*(int *)(&UNK_83c79ff0 + iVar4) == 0) ||
         (((&UNK_83c79fea)[iVar4] == '\0' || (*(short *)(&UNK_83c79ff0 + iVar4) != 0)))) {
        iVar4 = uVar9 * 0x28;
        puVar8 = &UNK_83c79fd4 + iVar4;
        if ((*(int *)(&UNK_83c79ff4 + iVar4) == 0) ||
           (((&UNK_83c79feb)[iVar4] == '\0' || (*(short *)(&UNK_83c79ff4 + iVar4) != 0)))) {
          iVar4 = uVar9 * 0x28;
          cVar1 = (&UNK_83c79fe1)[iVar4];
          iVar7 = (&DAT_83c79fec)[uVar9 * 10];
          (&UNK_83c79fe1)[iVar4] = cVar1 + 1U;
          if (*(byte *)(iVar7 + 0x39) <= (byte)(cVar1 + 1U)) {
            cVar1 = (&UNK_83c79fe2)[iVar4];
            (&UNK_83c79fe5)[iVar4] = 1;
            bVar3 = cVar1 + 1;
            (&UNK_83c79fe2)[iVar4] = bVar3;
            (&UNK_83c79fe1)[iVar4] = 0;
            uVar2 = (uint)*(byte *)(iVar7 + 0x41);
            if (bVar3 < uVar2) {
              (&UNK_83c79fe4)[iVar4] = cVar1;
              uVar2 = (uint)*(byte *)(iVar7 + 0x41);
            }
            uVar6 = (uint)(byte)(&UNK_83c79fe2)[iVar4];
            if ((uVar2 <= uVar6) && (uVar6 < *(byte *)(iVar7 + 0x38))) {
              (&UNK_83c79fe3)[iVar4] = 2;
              if (*(byte *)(iVar7 + 0x42) == 0) {
                trap(7);
              }
              (&UNK_83c79fe4)[iVar4] =
                   *(byte *)(iVar7 + 0x41) +
                   (char)((int)(uVar6 - *(byte *)(iVar7 + 0x41)) %
                         (int)(uint)*(byte *)(iVar7 + 0x42));
            }
            iVar7 = uVar9 * 0x28;
            puVar8 = &UNK_83c79fd4 + iVar7;
            iVar4 = (&DAT_83c79fec)[uVar9 * 10];
            bVar3 = (&UNK_83c79fe2)[iVar7];
            if ((uint)*(byte *)(iVar4 + 0x38) <= (uint)bVar3) {
              (&UNK_83c79fe3)[iVar7] = 3;
              (&UNK_83c79fe4)[iVar7] =
                   (bVar3 + *(char *)(iVar4 + 0x41) + *(char *)(iVar4 + 0x42)) -
                   *(char *)(iVar4 + 0x38);
            }
            if (((uint)*(byte *)(iVar4 + 0x38) + (uint)*(byte *)(iVar4 + 0x43) <= (uint)bVar3) &&
               (iVar4 != 0)) {
              sVar5 = *(short *)(&DAT_83c79fd0 + iVar7);
              goto LAB_83c26d28;
            }
          }
          iVar4 = uVar9 * 0x28;
          uVar2 = game_83c26dcc((int)(&DAT_83c79fd0 + iVar4));
          if (uVar2 != 0) {
            if (uVar2 == 0xfe) {
              puVar8 = &UNK_83c79fd4 + iVar4;
              if ((&DAT_83c79fec)[uVar9 * 10] != 0) {
                sVar5 = *(short *)(&DAT_83c79fd0 + iVar4);
                goto LAB_83c26d28;
              }
            }
            else if (uVar2 == 0xfd) {
              (&UNK_83c79fe2)[iVar4] = *(undefined1 *)((&DAT_83c79fec)[uVar9 * 10] + 0x38);
            }
          }
          goto LAB_83c26b38;
        }
        sVar5 = *(short *)(&DAT_83c79fd0 + iVar4);
      }
      else {
        sVar5 = *(short *)(&DAT_83c79fd0 + iVar4);
      }
LAB_83c26d28:
      game_83c21d20(sVar5);
      *(undefined4 *)(puVar8 + 0x18) = 0;
    }
LAB_83c26b38:
    uVar9 = uVar9 + 1 & 0xffff;
    if (299 < uVar9) {
      return 1;
    }
  } while( true );
}
