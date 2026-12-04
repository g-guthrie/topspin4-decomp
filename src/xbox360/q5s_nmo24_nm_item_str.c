/* Look up an item in the global table (lbl_88D41FC4+0xB4), read a word through fn_881CF1C8 and drop the
 * temporaries: the string inline, the item handle through 0x881876D0 (q5s_nmo24). Route: LTCG, /Oc.
 * The string temporary is a plain local here: `char *volatile` moves its reload from r7 to r11. */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef struct Q5sNmo24IsGlobal { char pad[0xB4]; void *table; } Q5sNmo24IsGlobal;
extern Q5sNmo24IsGlobal *lbl_88D41FC4;
extern void **ts4_acquire_item_88200D60(void **h, void *key, void *table);
extern u32 *fn_881CF1C8(char **out, void *item);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);

/* 0x881FD238 */
u32 ts4_item_word_881FD238(void *self, void *key)
{
    void *h;
    char *s;
    u32 r;
    void **it;
    (void)self;
    it = ts4_acquire_item_88200D60(&h, key, lbl_88D41FC4->table);
    r = *fn_881CF1C8(&s, *it);
    ts4_str_release(s);
    if (h)
        ts4_if_atomic_interlocked_dec_881876D0(h);
    return r;
}
