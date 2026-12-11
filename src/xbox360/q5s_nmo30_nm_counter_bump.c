/* q5s nmo30: 0x887CE690. Bumps the owner's counter (+0xc of the object at +0xc) and returns whether it has
 * reached the limit (*lim <= count). The target's `clrrwi r7,r9,0` copy of the new count is the store and
 * re-read through an identity accessor (clrrwi rule 1); a local `c` is needed so the owner pointer is loaded
 * once. */
typedef struct Q5sNmo30CtrBlk {
    int pad0[3];
    int n;                       /* +0xc */
} Q5sNmo30CtrBlk;
typedef struct Q5sNmo30CtrOwner {
    int pad0[3];
    Q5sNmo30CtrBlk *ctr;         /* +0xc */
} Q5sNmo30CtrOwner;

static __inline Q5sNmo30CtrBlk *q5s_nmo30_ctr(Q5sNmo30CtrBlk *c) { return c; }

int ts4_counter_bump_reached_887CE690(Q5sNmo30CtrOwner *o, int *lim)
{
    Q5sNmo30CtrBlk *c = o->ctr;
    q5s_nmo30_ctr(c)->n++;
    return q5s_nmo30_ctr(c)->n >= *lim;
}
