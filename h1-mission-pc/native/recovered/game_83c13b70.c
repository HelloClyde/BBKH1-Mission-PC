#include "recovered.h"

uint game_83c13b70(uchar param_1,uint *param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  uint uVar31;
  uint uVar32;
  uint uVar33;
  uint uVar34;
  uint uVar35;
  uint uVar36;
  uint uVar37;

  *param_2 = 0;
  *param_3 = 0;
  uVar34 = DAT_83c7912c;
  uVar33 = DAT_83c79128;
  uVar32 = DAT_83c79124;
  uVar31 = DAT_83c79120;
  uVar30 = DAT_83c7911c;
  uVar29 = DAT_83c79118;
  uVar28 = DAT_83c79114;
  uVar27 = DAT_83c79110;
  uVar26 = DAT_83c7910c;
  uVar25 = DAT_83c79108;
  uVar24 = DAT_83c79104;
  uVar23 = DAT_83c79100;
  uVar22 = DAT_83c790fc;
  uVar21 = DAT_83c790f8;
  uVar20 = DAT_83c790f4;
  uVar19 = DAT_83c790f0;
  uVar37 = DAT_83c790ec;
  uVar36 = DAT_83c790e8;
  uVar18 = DAT_83c790e4;
  uVar17 = DAT_83c790e0;
  uVar16 = DAT_83c790dc;
  uVar15 = DAT_83c790d8;
  uVar14 = DAT_83c790d4;
  uVar13 = DAT_83c790d0;
  uVar12 = DAT_83c790cc;
  uVar11 = DAT_83c790c8;
  uVar10 = DAT_83c790c4;
  uVar9 = DAT_83c790c0;
  uVar8 = DAT_83c790bc;
  uVar7 = DAT_83c790b8;
  uVar6 = DAT_83c790b4;
  uVar5 = DAT_83c790b0;
  uVar4 = DAT_83c790ac;
  uVar3 = DAT_83c790a8;
  uVar2 = DAT_83c790a4;
  uVar1 = DAT_83c79098;
  uVar35 = 0;
  switch(param_1) {
  case '\0':
    uVar35 = game_83c681dc(*param_2,DAT_83c790a4);
    *param_2 = uVar35;
    return uVar35;
  case '\x01':
    uVar35 = DAT_83c790a8;
    goto LAB_83c13bdc;
  case '\x02':
    uVar35 = DAT_83c790b0;
    goto LAB_83c13bf8;
  case '\x03':
    uVar35 = DAT_83c790b8;
    goto LAB_83c13c10;
  case '\x04':
    uVar35 = DAT_83c790c0;
    goto LAB_83c13c28;
  case '\x05':
    uVar35 = DAT_83c790c8;
    goto LAB_83c13c40;
  case '\x06':
    uVar35 = DAT_83c790d0;
    goto LAB_83c13c58;
  case '\a':
    uVar35 = DAT_83c790d8;
    goto LAB_83c13c70;
  case '\b':
    uVar35 = DAT_83c790e0;
    goto LAB_83c13c88;
  case '\t':
    *param_2 = DAT_83c790e8;
    uVar35 = uVar36;
    break;
  case '\n':
    uVar35 = DAT_83c790f0;
    goto LAB_83c13cb8;
  case '\v':
    uVar35 = DAT_83c790f8;
    goto LAB_83c13cd0;
  case '\f':
    uVar35 = DAT_83c79098;
    goto LAB_83c13ce8;
  case '\r':
    uVar35 = DAT_83c79104;
    goto LAB_83c13d00;
  case '\x0e':
    uVar35 = DAT_83c7910c;
    goto LAB_83c13d18;
  case '\x0f':
    uVar35 = DAT_83c79114;
    goto LAB_83c13d30;
  case '\x10':
    uVar35 = DAT_83c7911c;
    goto LAB_83c13d48;
  case '\x11':
    uVar35 = DAT_83c79124;
    goto LAB_83c13d60;
  case '\x12':
    uVar36 = DAT_83c7912c;
    goto LAB_83c13d78;
  case '\x13':
    uVar35 = DAT_83c790ac;
LAB_83c13d60:
    *param_2 = uVar35;
    uVar37 = uVar33;
    break;
  case '\x14':
    uVar35 = DAT_83c790b4;
LAB_83c13d48:
    *param_2 = uVar35;
    uVar37 = uVar31;
    break;
  case '\x15':
    uVar35 = DAT_83c790bc;
LAB_83c13d30:
    *param_2 = uVar35;
    uVar37 = uVar29;
    break;
  case '\x16':
    uVar35 = DAT_83c790c4;
LAB_83c13d18:
    *param_2 = uVar35;
    uVar37 = uVar27;
    break;
  case '\x17':
    uVar35 = DAT_83c790cc;
LAB_83c13d00:
    *param_2 = uVar35;
    uVar37 = uVar25;
    break;
  case '\x18':
    uVar35 = DAT_83c790d4;
LAB_83c13ce8:
    *param_2 = uVar35;
    uVar37 = uVar23;
    break;
  case '\x19':
    uVar35 = DAT_83c790dc;
LAB_83c13cd0:
    *param_2 = uVar35;
    uVar37 = uVar22;
    break;
  case '\x1a':
    uVar35 = DAT_83c790e4;
LAB_83c13cb8:
    *param_2 = uVar35;
    uVar37 = uVar20;
    break;
  case '\x1b':
    *param_2 = DAT_83c790ec;
    uVar36 = uVar37;
    goto LAB_83c13d78;
  case '\x1c':
    uVar35 = DAT_83c790f4;
LAB_83c13c88:
    *param_2 = uVar35;
    uVar37 = uVar18;
    break;
  case '\x1d':
    uVar35 = DAT_83c790fc;
LAB_83c13c70:
    *param_2 = uVar35;
    uVar37 = uVar16;
    break;
  case '\x1e':
    uVar35 = DAT_83c79100;
LAB_83c13c58:
    *param_2 = uVar35;
    uVar37 = uVar14;
    break;
  case '\x1f':
    uVar35 = DAT_83c79108;
LAB_83c13c40:
    *param_2 = uVar35;
    uVar37 = uVar12;
    break;
  case ' ':
    uVar35 = DAT_83c79110;
LAB_83c13c28:
    *param_2 = uVar35;
    uVar37 = uVar10;
    break;
  case '!':
    uVar35 = DAT_83c79118;
LAB_83c13c10:
    *param_2 = uVar35;
    uVar37 = uVar8;
    break;
  case '\"':
    uVar35 = DAT_83c79120;
LAB_83c13bf8:
    *param_2 = uVar35;
    uVar37 = uVar6;
    break;
  case '#':
    uVar35 = DAT_83c79128;
LAB_83c13bdc:
    *param_2 = uVar35;
    uVar37 = uVar4;
    break;
  case '$':
    *param_2 = DAT_83c7912c;
    return uVar34;
  case '%':
    uVar35 = DAT_83c79128;
    goto LAB_83c13e68;
  case '&':
    uVar35 = DAT_83c79120;
    goto LAB_83c13e80;
  case '\'':
    uVar35 = DAT_83c79118;
    goto LAB_83c13e98;
  case '(':
    uVar35 = DAT_83c79110;
    goto LAB_83c13eb0;
  case ')':
    uVar35 = DAT_83c79108;
    goto LAB_83c13ec8;
  case '*':
    uVar35 = DAT_83c79100;
    goto LAB_83c13ee0;
  case '+':
    uVar35 = DAT_83c790fc;
    goto LAB_83c13ef8;
  case ',':
    uVar35 = DAT_83c790f4;
    goto LAB_83c13f10;
  case '-':
    *param_2 = DAT_83c790ec;
    uVar35 = uVar37;
    uVar37 = uVar36;
    break;
  case '.':
    uVar35 = DAT_83c790e4;
    goto LAB_83c13f40;
  case '/':
    uVar35 = DAT_83c790dc;
    goto LAB_83c13f58;
  case '0':
    uVar35 = DAT_83c790d4;
    goto LAB_83c13f70;
  case '1':
    uVar35 = DAT_83c790cc;
    goto LAB_83c13f88;
  case '2':
    uVar35 = DAT_83c790c4;
    goto LAB_83c13fa0;
  case '3':
    uVar35 = DAT_83c790bc;
    goto LAB_83c13fb8;
  case '4':
    uVar35 = DAT_83c790b4;
    goto LAB_83c13fd0;
  case '5':
    uVar35 = DAT_83c790ac;
    goto LAB_83c13fe8;
  case '6':
    *param_3 = DAT_83c790a4;
    return uVar2;
  case '7':
    uVar35 = DAT_83c79124;
LAB_83c13fe8:
    *param_2 = uVar35;
    uVar37 = uVar3;
    break;
  case '8':
    uVar35 = DAT_83c7911c;
LAB_83c13fd0:
    *param_2 = uVar35;
    uVar37 = uVar5;
    break;
  case '9':
    uVar35 = DAT_83c79114;
LAB_83c13fb8:
    *param_2 = uVar35;
    uVar37 = uVar7;
    break;
  case ':':
    uVar35 = DAT_83c7910c;
LAB_83c13fa0:
    *param_2 = uVar35;
    uVar37 = uVar9;
    break;
  case ';':
    uVar35 = DAT_83c79104;
LAB_83c13f88:
    *param_2 = uVar35;
    uVar37 = uVar11;
    break;
  case '<':
    uVar35 = DAT_83c79098;
LAB_83c13f70:
    *param_2 = uVar35;
    uVar37 = uVar13;
    break;
  case '=':
    uVar35 = DAT_83c790f8;
LAB_83c13f58:
    *param_2 = uVar35;
    uVar37 = uVar15;
    break;
  case '>':
    uVar35 = DAT_83c790f0;
LAB_83c13f40:
    *param_2 = uVar35;
    uVar37 = uVar17;
    break;
  case '?':
    *param_2 = DAT_83c790e8;
LAB_83c13d78:
    *param_3 = uVar36;
    return uVar36;
  case '@':
    uVar35 = DAT_83c790e0;
LAB_83c13f10:
    *param_2 = uVar35;
    uVar37 = uVar19;
    break;
  case 'A':
    uVar35 = DAT_83c790d8;
LAB_83c13ef8:
    *param_2 = uVar35;
    uVar37 = uVar21;
    break;
  case 'B':
    uVar35 = DAT_83c790d0;
LAB_83c13ee0:
    *param_2 = uVar35;
    uVar37 = uVar1;
    break;
  case 'C':
    uVar35 = DAT_83c790c8;
LAB_83c13ec8:
    *param_2 = uVar35;
    uVar37 = uVar24;
    break;
  case 'D':
    uVar35 = DAT_83c790c0;
LAB_83c13eb0:
    *param_2 = uVar35;
    uVar37 = uVar26;
    break;
  case 'E':
    uVar35 = DAT_83c790b8;
LAB_83c13e98:
    *param_2 = uVar35;
    uVar37 = uVar28;
    break;
  case 'F':
    uVar35 = DAT_83c790b0;
LAB_83c13e80:
    *param_2 = uVar35;
    uVar37 = uVar30;
    break;
  case 'G':
    uVar35 = DAT_83c790a8;
LAB_83c13e68:
    *param_2 = uVar35;
    uVar37 = uVar32;
    break;
  default:
    goto switchD_83c13ba8_default;
  }
  *param_3 = uVar37;
switchD_83c13ba8_default:
  return uVar35;
}
