#include "recovered.h"

uint game_83c173c0(void)

{
  _Alignas(16) byte native_locals[96];
  bool bVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;





  game_83c37b40(99,'\x01',0);
  uVar6 = (uint)DAT_83c793a8;
  resource_draw(uVar6,0,0,0x1e0,0x110,0,0,0,0);
  game_83c37b40(99,'\x01',1);
  uVar5 = (uint)DAT_83c793a8;
  resource_draw(uVar5,DAT_83c6a9a8,DAT_83c6a9aa,0x6f,0x2b,0,0,0,0);
  game_83c3c1cc(0x2713,(*(int (*)[8])(native_locals+16)));
  uVar7 = 0;
  bVar1 = true;
  bVar2 = true;
  (*h1_gui->api_85c)();
  (*(int *)(native_locals+0)) = 0x144;
  (*h1_gui->api_858)(0x144,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
  do {
    (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
    if ((*(int *)(native_locals+0)) == 2) {
      uVar4 = 0;
      iVar3 = 0;
      do {
        if (((((int)*(short *)((int)&DAT_83c6a9a8 + iVar3) < (int)(short)(*(undefined4 *)(native_locals+8))) &&
             ((int)(short)(*(undefined4 *)(native_locals+8)) < *(short *)((int)&DAT_83c6a9a8 + iVar3) + 0x6f)) &&
            ((int)*(short *)((int)&DAT_83c6a9aa + iVar3) < (int)FIELD2((*(undefined4 *)(native_locals+8)),2))) &&
           ((int)FIELD2((*(undefined4 *)(native_locals+8)),2) < *(short *)((int)&DAT_83c6a9aa + iVar3) + 0x2b)) {
          bVar1 = false;
          uVar7 = uVar4;
          break;
        }
        uVar4 = uVar4 + 1 & 0xff;
        iVar3 = uVar4 << 2;
      } while (uVar4 < 4);
LAB_83c1764c:
      game_83c15d58(&(*(int *)(native_locals+0)));
      if (bVar2) {
        resource_draw(uVar6,0,0,0x1e0,0x110,0,0,0,0);
        bVar2 = false;
        resource_draw(uVar5,(&DAT_83c6a9a8)[uVar7 * 2],(&DAT_83c6a9aa)[uVar7 * 2],0x6f,0x2b,0,
                     (short)uVar7 * 0x2c,0,0);
      }
    }
    else {
      if (2 < (*(int *)(native_locals+0))) {
        if ((*(int *)(native_locals+0)) == 0x10) {
          if ((*(uint *)(native_locals+4)) == 0x69) {
LAB_83c17774:
            iVar3 = uVar7 + 3;
LAB_83c17778:
            uVar4 = iVar3 + (iVar3 >> 2) * -4 & 0xff;
          }
          else {
            uVar4 = uVar7;
            if ((int)(*(uint *)(native_locals+4)) < 0x6a) {
              if ((*(uint *)(native_locals+4)) == 0x1c) {
                bVar1 = false;
              }
              else if ((*(uint *)(native_locals+4)) == 0x67) goto LAB_83c17774;
            }
            else if (((*(uint *)(native_locals+4)) == 0x6a) || ((*(uint *)(native_locals+4)) == 0x6c)) {
              iVar3 = uVar7 + 1;
              goto LAB_83c17778;
            }
          }
LAB_83c176e8:
          bVar2 = true;
          uVar7 = uVar4;
        }
        else {
          if ((*(int *)(native_locals+0)) != 0x12) goto LAB_83c174f8;
          if ((*(uint *)(native_locals+4)) == 1) {
            uVar7 = 0xfe;
            goto LAB_83c17500;
          }
        }
        audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
        goto LAB_83c1764c;
      }
      if ((*(int *)(native_locals+0)) == 1) {
        uVar4 = 0;
        iVar3 = 0;
        do {
          if ((((int)*(short *)((int)&DAT_83c6a9a8 + iVar3) < (int)(short)(*(undefined4 *)(native_locals+8))) &&
              ((int)(short)(*(undefined4 *)(native_locals+8)) < *(short *)((int)&DAT_83c6a9a8 + iVar3) + 0x6f)) &&
             (((int)*(short *)((int)&DAT_83c6a9aa + iVar3) < (int)FIELD2((*(undefined4 *)(native_locals+8)),2) &&
              ((int)FIELD2((*(undefined4 *)(native_locals+8)),2) < *(short *)((int)&DAT_83c6a9aa + iVar3) + 0x2b))))
          goto LAB_83c176e8;
          uVar4 = uVar4 + 1 & 0xff;
          iVar3 = uVar4 << 2;
        } while (uVar4 < 4);
        goto LAB_83c1764c;
      }
    }
LAB_83c174f8:
    if (!bVar1) {
LAB_83c17500:
      if ((&DAT_83cc1080)[uVar6] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar6 * 0xc));
        (&DAT_83cc1080)[uVar6] = '\0';
      }
      if ((&DAT_83cc1080)[uVar5] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar5 * 0xc));
        (&DAT_83cc1080)[uVar5] = '\0';
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
      resource_release(0x2713);
      return uVar7;
    }
  } while( true );
}
