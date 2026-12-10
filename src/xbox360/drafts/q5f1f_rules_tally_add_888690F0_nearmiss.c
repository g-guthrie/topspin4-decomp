/* nearmiss: 5 off (perm best 5, 240 s); blocker: store scheduling only. Plain route (fn_check, no flags); LTCG /Oc gives
 * the same 5. Target keeps source order `stb used; stw key` (with the `clrlwi named` before both) and
 * `stw name; stw label`; ours emits the store of the parameter register (key, r29) one slot earlier both times.
 * Tried without effect: either statement order, block-local __restrict pointers, a bool local for `named == 1`,
 * a one-word struct for the key, int/u32 retyping, address-taken key (inline setters, pointer local),
 * inline match helper, name through a local, C++ with bool. An 8-byte {id,key} struct by value is wrong (std spill).
 * Solved on the way: the "found" block must come after the new-entry block (test `!cur->used` first), and the two
 * pooled strings are separate 12-byte function-scope locals (0x58 and 0x68; frame 0xB0). */
#include "include/ts4/ts4.h"

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5fPoolStr { char *first; char *last; char *cap; } Q5fPoolStr;
typedef struct Q5fNameSvc Q5fNameSvc;
struct Q5fNameSvc { struct { void *s[10]; void (*query)(Q5fNameSvc *self, u32 id, Q5fPoolStr *out); } *vt; };
typedef struct Q5fRegistry { char pad[0x238]; Q5fNameSvc *svc; } Q5fRegistry;
extern Q5fRegistry *lbl_88D45B1C;
extern char lbl_880C1320[];
void ts4_pool_str8_ctor_8816D1A8(Q5fPoolStr *s);
void ts4_destroy_owned_object(void *p);
u32 *ts4_build_name_from_literal_88865950(u32 *out, const char *s);
u32 *ts4_build_name_from_literal_88865A00(u32 *out, const char *s);
u32 *ts4_build_name_from_two_literals_888396C8(u32 *out, const char *s);

typedef struct Q5fOwnerRec { u8 pad00[0x38]; int name_rel; } Q5fOwnerRec;
Q5fOwnerRec *ts4_owner_rec_find_checked_888688C8(u32 owner, u32 key);
static const char *q5f_rel_str(int *rel) { return *rel != -1 ? *rel + (char *)rel : lbl_880C1320; }

typedef struct Q5fTally {
    u32 id; u32 name; u32 key; u32 label; u32 last; u32 extra; int total; u8 used; u8 pad1d[3];
} Q5fTally;

void ts4_tally_add_888690F0(Ts4RelArray *t, u32 id, u32 key, int amount, u32 last, u8 named, u32 extra)
{
    Q5fTally *end;
    Q5fTally *cur;
    u32 tmp;
    Q5fPoolStr s1;
    Q5fPoolStr s2;
    if (t) {
        end = 0;
        if (t->offset != -1)
            end = (Q5fTally *)((char *)t + t->offset) + t->count;
        cur = 0;
        if (t->offset != -1)
            cur = (Q5fTally *)((char *)t + t->offset);
        for (; cur != end; cur++) {
            if (!cur->used) {
                cur->used = 1;
                cur->key = key;
                if (named == 1) {
                    Q5fOwnerRec *rec;
                    cur->id = 0x6D48B5D9;
                    ts4_pool_str8_ctor_8816D1A8(&s1);
                    lbl_88D45B1C->svc->vt->query(lbl_88D45B1C->svc, id, &s1);
                    cur->name = *ts4_build_name_from_literal_88865950(&tmp, s1.first);
                    rec = ts4_owner_rec_find_checked_888688C8(key, id);
                    if (rec)
                        cur->label = *ts4_build_name_from_literal_88865A00(&tmp, q5f_rel_str(&rec->name_rel));
                    ts4_destroy_owned_object(s1.first);
                    cur->total = amount;
                    cur->extra = extra;
                    cur->last = last;
                    return;
                } else {
                    cur->id = id;
                    ts4_pool_str8_ctor_8816D1A8(&s2);
                    lbl_88D45B1C->svc->vt->query(lbl_88D45B1C->svc, id, &s2);
                    cur->name = *ts4_build_name_from_two_literals_888396C8(&tmp, s2.first);
                    cur->label = key;
                    ts4_destroy_owned_object(s2.first);
                    cur->total = amount;
                    cur->extra = extra;
                    cur->last = last;
                    return;
                }
            }
            if (id == cur->id && key == cur->key) {
                cur->total += amount;
                cur->last = last;
                return;
            }
        }
    }
}
