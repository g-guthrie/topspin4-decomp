/* nearmiss: 4 off with /Oc (slwi r9 vs target slwi r11,r11 reuse, then addi r8 vs r10); 2 off with /O1
 * (slwi reuse matches, but count+1 reuses r11 where target takes r10). Blocker: register-reuse
 * rotation (regalloc.md R3/M7 open case): the target mixes /O1-style reuse in the index and
 * /Oc-style fresh register in the increment. Tried: C++ member, inline Grow helper, data[count++],
 * pointer arithmetic, count = count + 1, /Os /Ot /O2, perm_auto (132 + 133 candidates).
 * Check: fn_check_ltcg.py <this> ts4_u64_list_append_885FF748=0x885FF748 --flags /Oc
 *   --context src/xbox360/fam3_msg_dtor.cpp --context src/xbox360/pp1_pool_primer.c
 *   --include ts4_msg_buffer_alloc_88278620 */
typedef unsigned int u32;
typedef unsigned long long u64;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
extern char *ts4_msg_buffer_alloc_88278620(int size);
extern void ts4_msg_pool_service_get_8864DFF0(void);
extern void ts4_registry_dispatch_888860A0(void *p);
typedef struct Ts4U64List { char pad[0xc]; u64 *data; u32 count; } Ts4U64List;

int ts4_u64_list_append_885FF748(Ts4U64List *self, u64 v)
{
    u64 *old = self->data;
    self->data = (u64 *)ts4_msg_buffer_alloc_88278620((self->count + 1) * 8);
    if (old != 0) {
        memcpy(self->data, old, self->count * 8);
        ts4_msg_pool_service_get_8864DFF0();
        ts4_registry_dispatch_888860A0((char *)old - 8);
    }
    self->data[self->count] = v;
    self->count++;
    return 1;
}
