/* 0x8819B530: narrow string Fork(nLength) (CSimpleStringT::Fork order): allocate a fresh header from the
 * old header's string manager, copy min(old length, nLength) + 1 characters (a lone terminator is stored
 * directly), keep the old length, release the old header (manager Free when the count reaches 0), attach. */
#include "include/ts4/ts4.h"
extern "C" long _InterlockedDecrement(volatile long *value);
extern "C" void *memcpy(void *, const void *, unsigned int);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
/* String manager behind Ts4StrHdr::alloc (IAtlStringMgr slot order; +0x10 per q5s_cont_misc.cpp). */
struct Ts4StrMgr {
    virtual void v00();
    virtual Ts4StrHdr *Allocate(int nChars, int nCharSize); /* +0x04 V 8819B530 */
    virtual void Free(Ts4StrHdr *d);                        /* +0x08 V 8819B530 */
    virtual void v0C();
    virtual Ts4StrHdr *GetNilString();                     /* +0x10 */
};
static inline char *str_chars(Ts4StrHdr *d) { return (char *)(d + 1); }
static inline void str_release(Ts4StrHdr *d)
{
    if (_InterlockedDecrement((volatile long *)&d->refs) == 0)
        ((Ts4StrMgr *)d->alloc)->Free(d);
}

extern "C" void ts4_string_fork_8819B530(Ts4String *s, int nLength)
{
    Ts4StrHdr *pOld = TS4_STR_HDR(s);
    int nOldLength = pOld->length;
    Ts4StrHdr *pNew = ((Ts4StrMgr *)pOld->alloc)->Allocate(nLength, 1);
    int n = (nOldLength < nLength ? nOldLength : nLength) + 1;
    if (n == 1)
        *str_chars(pNew) = 0;
    else
        memcpy(str_chars(pNew), str_chars(pOld), n);
    pNew->length = nOldLength;
    str_release(pOld);
    s->data = str_chars(pNew);
}
