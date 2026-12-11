/* nearmiss: 3 off; concrete blocker: target loads b->size into r10 then b->data into r11 and adds
 * r11,r10,r11; every C/C++ form (memcpy, struct assign, field stores, member Put, size-first locals,
 * perm_auto 102 candidates) loads data into r11 first (add r11,r11,r10). Sister 885F89D8 (u32 put)
 * matches with memcpy; the 8-byte memcpy expands to a byte loop here. Probably needs the original's
 * templated Put<T> helper shape (unknown) - retry when another msg-buffer Put<T> instance matches.
 * Check: fn_check_ltcg qq=0x885F88B0 --flags /Oc --include ts4_msg_buffer_alloc_88278620
 *   --include ts4_msg_pool_service_get_8864DFF0 --include ts4_registry_dispatch_888860A0
 *   --context src/xbox360/fam3_msg_dtor.cpp --context 'flags(/Ob1):src/xbox360/d2e_registry_dispatch_888860A0.c'
 *   --context src/xbox360/pp1_pool_primer.c */
#ifdef _MSC_VER
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
extern void ts4_msg_pool_service_get_8864DFF0(void);
extern void ts4_registry_dispatch_888860A0(void *p);
extern char *ts4_msg_buffer_alloc_88278620(unsigned int size);
typedef struct B { char pad[0xc]; char *data; unsigned int size; } B;
static __inline void buf_grow(B *b, unsigned int add)
{
    char *old = b->data;
    unsigned int n = b->size + add;
    b->data = ts4_msg_buffer_alloc_88278620(n);
    memset(b->data, 0, n);
    if (old) {
        memcpy(b->data, old, b->size);
        ts4_msg_pool_service_get_8864DFF0();
        ts4_registry_dispatch_888860A0(old - 8);
    }
}
typedef struct W8 { unsigned int a, b; } W8;
int qq(B *b, const W8 *v)
{
    buf_grow(b, 8);
    { W8 *d = (W8 *)(b->data + b->size); d->a = v->a; d->b = v->b; }
    b->size += 8;
    return 1;
}
