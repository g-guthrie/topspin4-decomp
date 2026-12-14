/* COM-style QueryInterface: a 16-byte interface id compare, else defer to the base. */
extern "C" {
#ifdef _MSC_VER
int memcmp(const void *a, const void *b, unsigned n);
#pragma intrinsic(memcmp)
#else
#include <string.h>
#endif
extern unsigned char lbl_830088A4[];
extern unsigned char lbl_830088B4[];
int ts4l_query_interface_83182CE8(void *self, const unsigned char *iid, void **out);
}
struct Obj {
    virtual void s0();
    virtual void addref();
};
extern "C" int fn_83183160(Obj *self, const unsigned char *iid, void **out)
{
    int result = 0;
    if (memcmp(iid, lbl_830088B4, 16) == 0) {
        *out = self ? (char *)self + 0x20 : 0;
        self->addref();
    } else if (memcmp(iid, lbl_830088A4, 16) == 0) {
        *out = self ? (char *)self + 0x24 : 0;
        self->addref();
    } else {
        result = ts4l_query_interface_83182CE8(self, iid, out);
    }
    return result;
}
