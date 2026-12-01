/* nearmiss: 37 off (plain and LTCG give the same; perm_auto best after 158 candidates); blocker: the target loads
 * size before rpos, keeps the n <= room path add below the bgt, does not CSE data+rpos on the wrap path and keeps
 * a mr r27,r3 copy in the duplicated tail. The sink is a C++ object with a vcall at slot 4 (Write); odds improve once
 * the owning class type (vtable + Write implementation) is reconstructed, since the target reads the ring fields
 * like an inline accessor (this->size, this->rpos) would. */
/* 0x886551F0: Ts4ByteRing::Read(dst, n, sink): copy n bytes out of a ring buffer, wrapping, either into dst or
 * through sink->Write. */
#ifdef _MSC_VER
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);
#else
#include <string.h>
#endif
struct Ts4ByteSink { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual int Write(const unsigned char *src, unsigned int n); };
struct Ts4ByteRing { unsigned char *data; unsigned int size; unsigned int unk08; unsigned int pos; unsigned int rpos;
    int Read(unsigned char *dst, unsigned int n, Ts4ByteSink *sink); };
int Ts4ByteRing::Read(unsigned char *dst, unsigned int n, Ts4ByteSink *sink) {
    int ok = 1;
    unsigned int room = size + -rpos;
    if (n <= room) {
        unsigned int end = rpos + n;
        if (sink) ok = sink->Write(data + rpos, n); else memcpy(dst, &data[rpos], n);
        rpos = (end == size) ? 0 : end;
    } else {
        if (sink) ok = sink->Write(data + rpos, room); else memcpy(dst, &data[rpos], room);
        n -= (room);
        if (sink) { rpos = n; ok = sink->Write(data, n); } else { memcpy(data, dst + room, n); rpos = n; }
    }
    return ok;
}
