/* nearmiss: 20 off (LTCG /Oc); nmo22 2026-12-03. 0x881CE950: assign a string key to a temporary,
 * fn_881C31D0(ts4_refslot_get_or_create_881CECD0(obj), &tmp, 0), then release the temporary inline
 * (_InterlockedDecrement on header -0x10; free through the allocator's vtable slot 2 at zero).
 * Residue: the target copies the decrement result (mr r11,r10) before cmpwi and allocates the
 * lwarx/msr pair in r10/r9 (ours r11/r10); size 0x8C vs 0x90.
 * Tried: inline release helper with ==0 and <=0, long local for the decrement result, helper returning
 * the count (rs/a..d.c). Untried: C++ string class with an inline dtor.
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> fn_881CE950=0x881CE950 --flags /Oc */
typedef unsigned int u32;
typedef struct Q5sNmo22RsStr { char *p; } Q5sNmo22RsStr;
typedef struct Q5sNmo22RsAlloc Q5sNmo22RsAlloc;
typedef struct Q5sNmo22RsAllocVt { void *f0; void *f4; void (*free)(Q5sNmo22RsAlloc *a, void *hdr); } Q5sNmo22RsAllocVt;
struct Q5sNmo22RsAlloc { Q5sNmo22RsAllocVt *vt; };
typedef struct Q5sNmo22RsHdr { Q5sNmo22RsAlloc *alloc; u32 f4; u32 f8; long refs; } Q5sNmo22RsHdr;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern void *ts4_assign_text_from_c_string(void *out, const char *s);
extern void *ts4_refslot_get_or_create_881CECD0(void *obj);
extern unsigned char fn_881C31D0(void *q, Q5sNmo22RsStr *s, int arg);
void fn_881CE950(void *self, void *obj, const char **key)
{
    Q5sNmo22RsStr s;
    Q5sNmo22RsHdr *h;
    (void)self;
    ts4_assign_text_from_c_string(&s, *key);
    fn_881C31D0(ts4_refslot_get_or_create_881CECD0(obj), &s, 0);
    h = (Q5sNmo22RsHdr *)(s.p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->alloc->vt->free(h->alloc, h);
}
