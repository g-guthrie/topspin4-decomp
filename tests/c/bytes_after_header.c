#include <assert.h>
#include <stddef.h>
#include "../../src/xbox360/bytes_after_header_88613AA8.c"
int main(void) {
    union { Ts4Header88613AA8 header; unsigned char data[256]; } image;
    _Static_assert(sizeof(image.header)==12 && offsetof(Ts4Header88613AA8,flags)==8, "Xbox layout");
    for (unsigned i=0;i<256;i++) {
        image.header.flags = i | 0xACDC0000;
        for (int n=20;n<=256;n++) {
            int expected=n-12-((i&2)?8:0);
            assert(ts4_bytes_after_header_88613AA8(&image.header,image.data+n)==expected);
        }
    }
}
