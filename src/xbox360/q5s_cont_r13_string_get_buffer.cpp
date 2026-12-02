/* Engine narrow string GetBuffer / PrepareWrite (CSimpleStringT order) (cont, r13). */
#include "include/ts4/ts4.h"

extern "C" void ts4_string_fork_8819B530(Ts4String *s, int nLength);

/* String manager behind Ts4StrHdr::alloc (IAtlStringMgr slot order). */
struct Q5sContStrMgr {
    virtual void v00();
    virtual Ts4StrHdr *Allocate(int nChars, int nCharSize);
    virtual void Free(Ts4StrHdr *d);
    virtual Ts4StrHdr *Reallocate(Ts4StrHdr *d, int nChars, int nCharSize); /* +0x0C V 8819B5F8 */
};

static inline void q5s_str_reallocate(Ts4String *s, int nLength)
{
    Ts4StrHdr *pOld = TS4_STR_HDR(s);
    Ts4StrHdr *pNew = ((Q5sContStrMgr *)pOld->alloc)->Reallocate(pOld, nLength, 1);
    s->data = (char *)(pNew + 1);
}

static inline void q5s_str_prepare_write2(Ts4String *s, int nLength)
{
    Ts4StrHdr *pOld = TS4_STR_HDR(s);
    if (pOld->length > nLength)
        nLength = pOld->length;
    if (pOld->refs > 1) {
        ts4_string_fork_8819B530(s, nLength);
    } else if (pOld->alloc_length < nLength) {
        int nNew = pOld->alloc_length;
        if (nNew > 1024)
            nNew += 1024;
        else
            nNew *= 2;
        if (nNew < nLength)
            nNew = nLength;
        q5s_str_reallocate(s, nNew);
    }
}

/* 0x8819B5F8: make the buffer unshared and at least nLength characters long; returns the data pointer. */
extern "C" char *ts4_string_get_buffer_8819B5F8(Ts4String *s, int nLength)
{
    Ts4StrHdr *pOld = TS4_STR_HDR(s);
    int nShared = 1 - pOld->refs;
    int nTooShort = pOld->alloc_length - nLength;
    if ((nShared | nTooShort) < 0)
        q5s_str_prepare_write2(s, nLength);
    return s->data;
}
