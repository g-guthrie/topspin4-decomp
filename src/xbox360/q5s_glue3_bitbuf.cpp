/* Swing_DLL.xex glue 0x88936D50: bit buffer assign: clear, reserve (bits+7)/8 bytes through the virtual
 * capacity/reserve slots, copy the bit count and word +8, then memcpy the payload. Returns self. */
typedef unsigned int u32;
#ifdef _MSC_VER
extern "C" void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
class GlueBitBuf {
public:
    virtual void v00();
    virtual const void *data() const;   /* +0x04 */
    virtual u32 capacity();             /* +0x08 */
    virtual void *wdata();              /* +0x0C */
    virtual bool reserve(u32 bytes);    /* +0x10 */
    u32 bits;   /* +0x04 */
    u32 w8;     /* +0x08 */
    u32 wc;     /* +0x0C */
};

extern "C" GlueBitBuf *ts4_glue_bitbuf_assign_88936D50(GlueBitBuf *self, const GlueBitBuf *o)
{
    self->bits = 0;
    self->w8 = 0;
    self->wc = 0;
    u32 need = (o->bits + 7) >> 3;
    bool ok = self->capacity() >= need;
    if (!ok)
        ok = self->reserve(need);
    if (ok) {
        self->bits = o->bits;
        *(volatile u32 *)&self->w8 = o->w8;
        u32 n = (*(volatile u32 *)&self->bits + 7) >> 3;
        if (n != 0) {
            const void *s = o->data();
            void *d = self->wdata();
            memcpy(d, s, n);
        }
    }
    return self;
}
