/* nmo31: 0x887D9A58 flushes a vector of 0x24-byte entries: clear the counters, run fn_887D9160 on every used and not-done entry, erase all entries, then destroy the owned object. Matches only as a C++ member (this = the vector): member indexing gives the offset-first add/lbzx (lever K); as a C function the add operands swap (2 off). LTCG route, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo31Ve_Elem { u8 used; u8 done; u8 pad[0x22]; } Q5sNmo31Ve_Elem;
struct Q5sNmo31Ve_Vec {
    Q5sNmo31Ve_Elem *begin; Q5sNmo31Ve_Elem *end; Q5sNmo31Ve_Elem *cap; u32 fc; u8 f10;
    Q5sNmo31Ve_Elem &operator[](u32 i) { return begin[i]; }
    u32 size() { return end - begin; }
    void Flush(void **owner);
};

extern "C" void fn_887D9160(Q5sNmo31Ve_Elem *e, void **owner);
extern "C" void ts4_vector_erase_range_881BB8C0(Q5sNmo31Ve_Vec *v, Q5sNmo31Ve_Elem *first, Q5sNmo31Ve_Elem *last);
extern "C" void ts4_destroy_owned_object(void *obj);

static __inline u32 q5s_nmo31_ve_size(Q5sNmo31Ve_Vec *v) { return v->end - v->begin; }

void Q5sNmo31Ve_Vec::Flush(void **owner)
{
    u32 i;
    fc = 0;
    f10 = 0;
    if (0 < size()) {
        for (i = 0; i < size(); i++) {
            Q5sNmo31Ve_Elem *e = &begin[i];
            if (e->used && !e->done)
                fn_887D9160(e, owner);
        }
        ts4_vector_erase_range_881BB8C0(this, begin, end);
    }
    if (*owner)
        ts4_destroy_owned_object(*owner);
}
