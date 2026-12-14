/* Swing_DLL.xex. Copy three vectors and selected scalar fields into the output record. */
#include "ts4_vector.h"
typedef unsigned long ts4_word;
#define AT(type, base, offset) (*(type *)((char *)(base) + (offset)))

void fn_8846B678(ts4_word source, ts4_word dest)
{
    __vector4 vv1;
    __vector4 vv3;
    __vector4 vv4;
    ts4_word mode;
    ts4_word owner;

    vv1 = AT(__vector4, source, 16);
    AT(__vector4, dest, 16) = vv1;
    AT(ts4_word, dest, 32) = AT(ts4_word, source, 760);
    vv3 = AT(__vector4, source, 720);
    AT(__vector4, dest, 48) = vv3;
    vv4 = AT(__vector4, source, 736);
    AT(__vector4, dest, 64) = vv4;
    AT(float, dest, 80) = (AT(float, AT(ts4_word, source, 108), 4));
    AT(ts4_word, dest, 84) = AT(ts4_word, source, 112);
    AT(ts4_word, dest, 88) = AT(ts4_word, source, 120);
    owner = AT(ts4_word, source, 396);
    if (owner != 0) {
        mode = AT(ts4_word, owner, 44);
    } else {
        mode = 3;
    }
    AT(unsigned char, dest, 40) = (unsigned char)mode;
    AT(float, dest, 92) = (AT(float, AT(ts4_word, source, 116), 7744));
    AT(float, dest, 100) = (AT(float, AT(ts4_word, source, 116), 7748));
    /* Both stores target +0x88 in the original, at 0x8846B700 and 0x8846B708. */
    AT(float, dest, 136) = AT(float, source, 188);
    AT(float, dest, 136) = AT(float, source, 192);
    AT(unsigned char, dest, 144) = (unsigned char)AT(unsigned char, source, 196);
    AT(ts4_word, dest, 104) = AT(ts4_word, source, 80);
    AT(ts4_word, dest, 108) = AT(ts4_word, source, 752);
    AT(ts4_word, dest, 96) = AT(ts4_word, source, 756);
    AT(unsigned char, dest, 112) = (unsigned char)AT(unsigned char, source, 768);
    AT(float, dest, 36) = AT(float, source, 512);
    AT(float, dest, 116) = AT(float, source, 420);
    AT(float, dest, 120) = AT(float, source, 424);
    AT(ts4_word, dest, 124) = AT(ts4_word, source, 692);
    AT(ts4_word, dest, 128) = AT(ts4_word, source, 696);
    AT(unsigned char, dest, 132) = (unsigned char)AT(unsigned char, source, 708);
    AT(unsigned char, dest, 164) = (unsigned char)AT(unsigned char, source, 709);
    AT(unsigned char, dest, 165) = (unsigned char)AT(unsigned char, source, 710);
    AT(unsigned char, dest, 166) = (unsigned char)AT(unsigned char, source, 711);
    AT(float, dest, 148) = (*(float *)((char *)((AT(ts4_word, AT(ts4_word, source, 108), 108))) + 0));
    AT(ts4_word, dest, 152) = (*(ts4_word *)((char *)((AT(ts4_word, AT(ts4_word, source, 108), 108))) + 4));
    AT(unsigned char, dest, 145) = (unsigned char)(AT(unsigned char, AT(ts4_word, source, 108), 104));
    AT(unsigned char, dest, 167) = (unsigned char)AT(unsigned char, source, 198);
    AT(float, dest, 172) = AT(float, source, 204);
    AT(unsigned char, dest, 180) = (unsigned char)AT(unsigned char, source, 208);
    AT(ts4_word, dest, 176) = AT(ts4_word, source, 212);
    AT(ts4_word, dest, 184) = AT(ts4_word, source, 216);
    AT(float, dest, 168) = AT(float, source, 200);
    AT(unsigned char, dest, 188) = (unsigned char)AT(unsigned char, source, 197);
    AT(unsigned char, dest, 189) = (unsigned char)AT(ts4_word, source, 220);
    AT(float, dest, 200) = (AT(float, AT(ts4_word, source, 8), 36));
    AT(unsigned char, dest, 190) = (unsigned char)AT(unsigned char, source, 184);
    AT(unsigned char, dest, 196) = (unsigned char)AT(unsigned char, source, 160);
    AT(ts4_word, dest, 192) = AT(ts4_word, source, 164);
    return;
}
