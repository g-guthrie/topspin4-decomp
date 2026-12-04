/* nearmiss: 7 off; concrete blocker: self and the crc h are allocated to swapped callee-saved registers (target self=r29, h=r30); the free-function form gives the same swap. Check: ?tally@EngNameTally@@QAAXPBD@Z=0x8863b5f8, context pp1_pool_primer.c only (auto-context pulls the find source and changes saved registers). */
/* Swing_DLL.xex 0x8863B5F8: tallies a name by its crc32 hash in a flat vector<u32> of
   (hash, count) pairs at +0x408: finds the hash, bumps the count after it, or appends (hash, 0). */
typedef unsigned int u32;

extern "C" u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern "C" const u32 *fn_881ABC10(const u32 *first, const u32 *last, const u32 *val);
extern "C" void ts4_vector_realloc_insert_88263908(void *vec, void *where, void *item, int count, int flag);

struct EngU32Vec {
    u32 *first;
    u32 *last;
    u32 *cap;

    void push_back(const u32 &v)
    {
        if (last != cap) {
            u32 *p = last;
            if (p)
                *p = v;
            ++last;
        } else
            ts4_vector_realloc_insert_88263908(this, last, (void *)&v, 1, 1);
    }
};

struct EngNameTally {
    char pad[0x408];
    EngU32Vec hits;

    void tally(const char *s);
};

void EngNameTally::tally(const char *s)
{
    u32 h = ts4_crc32_cstr_seed_88608590(0, s);
    u32 key = h;
    EngNameTally *self = this;
    u32 *end = self->hits.last;
    u32 *it = (u32 *)fn_881ABC10(self->hits.first, end, &key);
    EngU32Vec *v = &self->hits;
    if (end == it) {
        key = h;
        v->push_back(key);
        key = 0;
        v->push_back(key);
    } else {
        ++it;
        ++*it;
    }
}
