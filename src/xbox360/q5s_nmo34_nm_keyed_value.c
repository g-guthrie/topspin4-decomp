/* Swing_DLL.xex 0x887F8218 (0x114, LTCG /Oc): look up the value for *key in an object's 8-byte key/value vector (+0x48/+0x4c). When *id is not the engine default id (lbl_88D45B1C +0x27c), search only the object ts4_find_object_by_id_887F7678 returns (0 if absent from its vector); otherwise, or when no such object exists, return the first non-zero value found across all non-null objects of the pointer vector at +0x34/+0x38. Lever: the lookup helper uses a result local set to 0 and break (li r3,0 before the loop), not return-in-loop. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34FkPair { u32 key; void *val; } Q5sNmo34FkPair;
typedef struct Q5sNmo34FkObj {
    u8 pad[0x48];
    Q5sNmo34FkPair *begin;      /* +0x48 */
    Q5sNmo34FkPair *end;        /* +0x4c */
} Q5sNmo34FkObj;
typedef struct Q5sNmo34FkSelf {
    u8 pad[0x34];
    Q5sNmo34FkObj **begin;      /* +0x34 */
    Q5sNmo34FkObj **end;        /* +0x38 */
} Q5sNmo34FkSelf;
typedef struct Q5sNmo34FkEng { u8 pad[0x27c]; u32 id; } Q5sNmo34FkEng;
extern Q5sNmo34FkEng *lbl_88D45B1C;
extern Q5sNmo34FkObj *ts4_find_object_by_id_887F7678(Q5sNmo34FkSelf *s, const u32 *id);
static __inline void *q5s_nmo34_fk_lookup(Q5sNmo34FkObj *o, const u32 *key)
{
    Q5sNmo34FkPair *p;
    void *r = 0;
    for (p = o->begin; p != o->end; p++) {
        if (p->key == *key) {
            r = p->val;
            break;
        }
    }
    return r;
}
void *ts4_find_keyed_value_887F8218(Q5sNmo34FkSelf *self, const u32 *key, const u32 *id)
{
    u32 i, n;
    if (*id != lbl_88D45B1C->id) {
        Q5sNmo34FkObj *o = ts4_find_object_by_id_887F7678(self, id);
        if (o) return q5s_nmo34_fk_lookup(o, key);
    }
    n = self->end - self->begin;
    for (i = 0; i < n; i++) {
        Q5sNmo34FkObj *o = self->begin[i];
        if (o) {
            void *v = q5s_nmo34_fk_lookup(o, key);
            if (v) return v;
        }
    }
    return 0;
}
