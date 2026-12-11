/* nmo31: 0x887CB8B8 looks up the 0x10-byte entry for *key in the table vector at +0x1C, copies the key to out, and when the entry exists reads its 8-byte value (ts4_call_seq_XNetLogonGetTitleID_884F1EE8(user, entry->setting, 8, &v, 0)) into out->hi/lo. Returns 1 on success. Two things are needed: memset zeroing (the std goes through a separate addi r10 pointer) and the C++ member form (this = table), which moves user into r3 early with mr r10,r3; mr r3,r4. The C function form is 26 off. LTCG route, no context. */
typedef unsigned int u32;
typedef unsigned long long u64;
#ifdef _MSC_VER
extern "C" void *memset(void *d, int c, unsigned int n);
#pragma intrinsic(memset)
#else
#include <string.h>
#endif
struct Q5sNmo31XsEnt { u32 key; u32 pad[2]; void *setting; };
struct Q5sNmo31XsOut { u32 key; u32 hi; u32 lo; };
struct Q5sNmo31XsVal { u32 lo, hi; };
extern "C" u32 ts4_call_seq_XNetLogonGetTitleID_884F1EE8(int a, void *b, int c, void *d, int e);
struct Q5sNmo31XsTbl {
    char pad[0x1c]; Q5sNmo31XsEnt *b, *e;
    int Read(int user, const u32 *key, Q5sNmo31XsOut *out);
};

int Q5sNmo31XsTbl::Read(int user, const u32 *key, Q5sNmo31XsOut *out)
{
    Q5sNmo31XsEnt *it;
    int r = 0;
    for (it = b; it != e; ++it)
        if (*key == it->key)
            break;
    out->key = *key;
    if (e != it) {
        Q5sNmo31XsVal v;
        memset(&v, 0, sizeof v);
        if (ts4_call_seq_XNetLogonGetTitleID_884F1EE8(user, it->setting, 8, &v, 0) == 0) {
            out->hi = v.hi;
            out->lo = v.lo;
            r = 1;
        }
    }
    return r;
}
