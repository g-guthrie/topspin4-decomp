/* nmo32: 0x887E6380 runs fn_887D9160 on every used and not-done 0x24-byte entry of a
 * slot vector (when the vector is non-empty and the live count fc is non-zero), then hands
 * a copy of the owner handle (fn_88166BC0 copy-ctor) to fn_887E61A0 with slot index fc + 1,
 * and finally destroys the caller's owner object. Matches only as a C++ member (lever K:
 * member indexing gives the offset-first add/lbzx) with the explicit `0 < fc` guard around a
 * do-while (a plain for loop hoists `li r29,0` above the guard). LTCG route, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo32Sb_Elem { u8 used; u8 done; u8 pad[0x22]; } Q5sNmo32Sb_Elem;
typedef struct Q5sNmo32Sb_Own { void *p; void *last; void *cap; } Q5sNmo32Sb_Own;
struct Q5sNmo32Sb_Vec {
    Q5sNmo32Sb_Elem *begin; Q5sNmo32Sb_Elem *end; Q5sNmo32Sb_Elem *cap; u32 fc;
    u32 size() { return end - begin; }
    void Broadcast(Q5sNmo32Sb_Own *owner);
};

extern "C" void fn_887D9160(Q5sNmo32Sb_Elem *e, Q5sNmo32Sb_Own *owner);
extern "C" Q5sNmo32Sb_Own *fn_88166BC0(Q5sNmo32Sb_Own *dst, Q5sNmo32Sb_Own *src);
extern "C" void fn_887E61A0(Q5sNmo32Sb_Vec *v, u32 slot, Q5sNmo32Sb_Own *owner);
extern "C" void ts4_destroy_owned_object(void *obj);

void Q5sNmo32Sb_Vec::Broadcast(Q5sNmo32Sb_Own *owner)
{
    Q5sNmo32Sb_Own copy;
    u32 i;
    if (0 < size()) {
        if (0 < fc) {
            i = 0;
            do {
                Q5sNmo32Sb_Elem *e = &begin[i];
                if (e->used && !e->done)
                    fn_887D9160(e, owner);
                i++;
            } while (i < fc);
        }
    }
    fn_887E61A0(this, fc + 1, fn_88166BC0(&copy, owner));
    if (owner->p)
        ts4_destroy_owned_object(owner->p);
}
