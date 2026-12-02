/* nearmiss: 13 off (nmo9 2026-12-02, LTCG /Oc); blocker: stack slot sharing and register assignment.
 * Swing_DLL.xex 0x88203888 (0xE4): copy self->src->name (fn_8818EB10), crc32 it and cancel matching queries
 * (882108C8 on lbl_88D41FC4->queries), fetch the object by name (881E9010), call vt[0x48/4](o, 0), release it
 * (881876D0), then release the string inline (_InterlockedDecrement at name-0x10+0xC).
 * Right: `char *volatile name`, `Obj *volatile o` (lever AH). Wrong: the target shares slot 0x54 between the hash key
 * and the out object (frame 0x70) and keeps p in r30, lbl_88D41FC4 base in r31, o in r31.
 * Tried: union or one shared variable for both slots (frame right, 15-16 off, but slots swapped: shared 0x50, name
 * 0x54), block-scoped locals, C++ temporaries (const u32 &key, Ref holder by value), inline fetch helper. */
typedef unsigned int u32;
typedef struct Q5sNmo9QrAlloc Q5sNmo9QrAlloc;
typedef struct Q5sNmo9QrAllocVt { void *f0; void *f4; void (*free)(Q5sNmo9QrAlloc *a, void *hdr); } Q5sNmo9QrAllocVt;
struct Q5sNmo9QrAlloc { Q5sNmo9QrAllocVt *vt; };
typedef struct Q5sNmo9QrHdr { Q5sNmo9QrAlloc *alloc; u32 f4; u32 f8; long refs; } Q5sNmo9QrHdr;
typedef struct Q5sNmo9QrObj Q5sNmo9QrObj;
typedef struct Q5sNmo9QrObjVt { void *slots[18]; void (*f48)(Q5sNmo9QrObj *o, u32 a); } Q5sNmo9QrObjVt;
struct Q5sNmo9QrObj { Q5sNmo9QrObjVt *vt; };
typedef struct Q5sNmo9QrSrc { unsigned char pad[0x60]; char *name; } Q5sNmo9QrSrc;
typedef struct Q5sNmo9QrSelf { unsigned char pad[0x6c8]; Q5sNmo9QrSrc *src; } Q5sNmo9QrSelf;
typedef struct Q5sNmo9QrMgr { unsigned char pad[0x70]; void *queries; } Q5sNmo9QrMgr;
typedef struct Q5sNmo9QrKey { u32 hash; } Q5sNmo9QrKey;

extern Q5sNmo9QrMgr *lbl_88D41FC4;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern void fn_8818EB10(char *volatile *out, char *const *src);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void ts4_query_cancel_matching_882108C8(void *owner, int kind, const Q5sNmo9QrKey *key, int restart);
extern void ts4_if_get_u32_off4_881E9010(Q5sNmo9QrObj **out, Q5sNmo9QrMgr *mgr, char *volatile *name);
extern void ts4_if_atomic_interlocked_dec_881876D0(Q5sNmo9QrObj *o);

void ts4_query_restart_by_name_88203888(Q5sNmo9QrSelf *self)
{
    char *volatile name;
    char *p;
    Q5sNmo9QrHdr *h;
    fn_8818EB10(&name, &self->src->name);
    p = name;
    {
        Q5sNmo9QrKey k;
        k.hash = ts4_crc32_cstr_seed_88608590(0, p);
        ts4_query_cancel_matching_882108C8(lbl_88D41FC4->queries, 0, &k, 0);
    }
    {
        Q5sNmo9QrObj *volatile o;
        Q5sNmo9QrObj *q;
        ts4_if_get_u32_off4_881E9010((Q5sNmo9QrObj **)&o, lbl_88D41FC4, &name);
        q = o;
        q->vt->f48(q, 0);
        ts4_if_atomic_interlocked_dec_881876D0(q);
    }
    h = (Q5sNmo9QrHdr *)(p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->alloc->vt->free(h->alloc, h);
}
