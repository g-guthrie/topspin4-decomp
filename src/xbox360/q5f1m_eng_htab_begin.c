/* q5f1m_eng: bucketed hash table begin(), 0x881EE260 (LTCG route, no /Oc; context pool primer).
 * Returns {table, first node} of the first used bucket, or {table, 0} for an empty table.
 * The loop is written rotated by hand (while + bottom test): the second `i < nbuckets` use is what puts the
 * bucket count in r9 ahead of the bucket array (r8); a plain for loop gives the two registers swapped (6 off). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1mHbNode Q5f1mHbNode;
typedef struct Q5f1mHbTab { u8 pad0[0x14]; Q5f1mHbNode **buckets; u32 count; u32 nbuckets; } Q5f1mHbTab;
typedef struct Q5f1mHbPos { Q5f1mHbTab *t; Q5f1mHbNode *n; } Q5f1mHbPos;

static __inline void q5f1m_hb_pos_init(Q5f1mHbPos *r, Q5f1mHbTab *t, Q5f1mHbNode *const *pn)
{
    r->t = t;
    r->n = *pn;
}

void ts4_htab_begin_881EE260(Q5f1mHbPos *r, Q5f1mHbTab *t)
{
    if (t->count != 0) {
        u32 i = 0;
        while (i < t->nbuckets) {
            if (t->buckets[i] != 0) {
                q5f1m_hb_pos_init(r, t, &t->buckets[i]);
                return;
            }
            i++;
            if (i >= t->nbuckets)
                break;
        }
    }
    r->t = t;
    r->n = 0;
}
