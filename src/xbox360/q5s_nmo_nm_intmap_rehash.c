/*
 * q5s nmo: int map rehash (Swing_DLL.xex 0x88423E28, /Oc).
 * Rehashes an int map (keys then values in one block): allocates 2*newCap words (kind 0x17), marks the
 * newCap key slots empty (-1), sets flags 0 and last = newCap - 1, reinserts each old key/value pair
 * through fn_88423660, then frees the old block unless it was externally owned (flags bit 31).
 * Operand order: the fill loop reads the slots pointer through an address-taken local (index-first
 * stwx); storing flags before last puts `cmpwi oldCap` ahead of the last store as in the target.
 */
extern unsigned int lbl_88CACF08;
void *KeTlsGetValue(unsigned int index);
void fn_8841A590(void *allocator, void *object, unsigned int size, int kind);
void *fn_8841A510(void *allocator, unsigned int size, int kind);

typedef struct Q5sNmoMap_IntMap { int *slots; int flags; int last; } Q5sNmoMap_IntMap;
void fn_88423660(Q5sNmoMap_IntMap *m, int key, int value);

static __inline int *q5s_nmo_map_slots(Q5sNmoMap_IntMap *m)
{
    int *b;
    int **pb = &b;
    *pb = m->slots;
    return b;
}

void ts4_intmap_rehash_88423E28(Q5sNmoMap_IntMap *m, int newCap)
{
    int *old = m->slots;
    int external = m->flags & 0x80000000;
    int oldCap = m->last + 1;
    int i;
    void *alloc = KeTlsGetValue(lbl_88CACF08);
    m->slots = (int *)fn_8841A510(alloc, newCap * 2 * sizeof(int), 0x17);
    for (i = 0; i < newCap; i++)
        q5s_nmo_map_slots(m)[i] = -1;
    m->flags = 0;
    m->last = newCap - 1;
    for (i = 0; i < oldCap; i++) {
        if (old[i] != -1)
            fn_88423660(m, old[i], old[oldCap + i]);
    }
    if (external == 0) {
        void *alloc2 = KeTlsGetValue(lbl_88CACF08);
        fn_8841A590(alloc2, old, oldCap * 2 * sizeof(int), 0x17);
    }
}
