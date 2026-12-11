/*
 * q5s nmo: record sync (Swing_DLL.xex 0x888C5760, /Oc).
 * For the four source records of the self-relative block at +0x78 (0x140 bytes each): when active (+0x120)
 * and both flags +0x48/+0x49 are set, copies f54/f50/(u16)f4c into the destination record (+0x7c block,
 * 0x10 bytes each) and sets on = 1, else on = 0; always stores the index into dst->idx.
 * Operand order: the else-branch accessor copies the byte offset through an address-taken local and the
 * index-store accessor copies the block's rel field through one (Lever A per site); the other sites use
 * the plain accessor.
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Q5sNmoSync_SRec {
    char p0[0x48];
    u8 b48, b49;
    char p4a[2];
    int f4c, f50, f54;
    char p58[0xc8];
    u8 active;
    char p121[0x1f];
};
struct Q5sNmoSync_DRec {
    u8 idx;
    char p1;
    u16 f2;
    int f4, f8;
    u8 on;
    char pd[3];
};
struct Q5sNmoSync_SBlk {
    int rel;
    Q5sNmoSync_SRec *at(u32 i) { return &((Q5sNmoSync_SRec *)((char *)this + rel))[i]; }
};
struct Q5sNmoSync_DBlk {
    int rel;
    Q5sNmoSync_DRec *at(u32 i) { return &((Q5sNmoSync_DRec *)((char *)this + rel))[i]; }
    Q5sNmoSync_DRec *at_rel_v(u32 i)
    {
        int r;
        int *pr = &r;
        *pr = rel;
        return &((Q5sNmoSync_DRec *)((char *)this + r))[i];
    }
    Q5sNmoSync_DRec *at_off_v(u32 i)
    {
        u32 o;
        u32 *po = &o;
        *po = i * sizeof(Q5sNmoSync_DRec);
        return (Q5sNmoSync_DRec *)((char *)this + (rel + o));
    }
};
struct Q5sNmoSync_Obj {
    char p0[0x78];
    Q5sNmoSync_SBlk *src;
    Q5sNmoSync_DBlk *dst;
    void sync();
};

void Q5sNmoSync_Obj::sync()
{
    if (src) {
        for (u8 i = 0; i < 4; i++) {
            Q5sNmoSync_SRec *s = src->at(i);
            if (s->active && s->b48 && s->b49) {
                dst->at(i)->on = 1;
                dst->at(i)->f8 = s->f54;
                dst->at(i)->f4 = s->f50;
                {
                    u16 f2 = (u16)s->f4c;
                    dst->at(i)->f2 = f2;
                }
            } else {
                dst->at_off_v(i)->on = 0;
            }
            dst->at_rel_v(i)->idx = i;
        }
    }
}
