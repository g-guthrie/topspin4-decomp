/* Render-texture name lookup: CRC-32 of the name after its last path part ('/'), looked up in the
 * display's render-texture name map (eng subsystem, Q5S round 3). */
#include "include/ts4/ts4.h"
#include "include/ts4/render.h"

typedef unsigned int u32;

extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

/* String manager behind Ts4StrHdr::alloc: slot 2 (+0x08) frees a header. */
typedef struct Ts4StrMgrVt { void *v00; void *v04; void (*Free)(void *mgr, Ts4StrHdr *d); } Ts4StrMgrVt;
typedef struct Ts4StrMgrObj { Ts4StrMgrVt *vt; } Ts4StrMgrObj;

extern Ts4RendDisplay *lbl_88D45AD4;             /* g_Display */
extern int ts4_if_call_seq_u32_off0_8819B8D0(Ts4String *s, int ch, int from);           /* Find */
extern Ts4String *ts4_string_mid_8819BD70(Ts4String *out, Ts4String *src, int start, int count);
extern void ts4_call_seq_u32_off0_8819AD80(Ts4String *s);                             /* ~CString */
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);

static __inline Ts4RendNameEntry *ts4_name_find(Ts4RendNameEntry *first, Ts4RendNameEntry *last, const u32 *key)
{
    for (; first != last; ++first)
        if (first->key == *key)
            break;
    return first;
}

static __inline void ts4_str_release(Ts4StrHdr *d)
{
    if (_InterlockedDecrement((volatile long *)&d->refs) == 0) {
        Ts4StrMgrObj *m = (Ts4StrMgrObj *)d->alloc;
        m->vt->Free(m, d);
    }
}

/* 0x8863AE08: true when the display has a render texture registered under `name` (a string passed by value: the callee releases it). */
int ts4_rtex_name_known_8863AE08(Ts4String *name)
{
    int pos = ts4_if_call_seq_u32_off0_8819B8D0(name, '/', 0);
    u32 crc;
    int index;
    int found;
    if (pos != -1) {
        Ts4String tail;
        int start = pos + 1;
        ts4_string_mid_8819BD70(&tail, name, start, TS4_STR_HDR(name)->length - start);
        crc = ts4_crc32_cstr_seed_88608590(0, tail.data);
        ts4_call_seq_u32_off0_8819AD80(&tail);
    } else {
        crc = ts4_crc32_cstr_seed_88608590(0, name->data);
    }
    {
        Ts4RendNameMap *m = &lbl_88D45AD4->textures->names;
        Ts4RendNameEntry *it = ts4_name_find(m->begin, m->end, &crc);
        if (it != m->end)
            index = it->value;
        else
            index = -1;
    }
    found = index != -1;
    ts4_str_release(TS4_STR_HDR(name));
    return found;
}
