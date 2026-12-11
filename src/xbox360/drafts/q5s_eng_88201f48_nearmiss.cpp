/* nearmiss: 9 off; concrete blocker: a pure r10/r11 numbering swap in two places (the lis pair for lbl_880E9B48/lbl_880E9B38 and the {list, head} iterator temp); structure, ld/std iterator copy, operator== load order and loop shape all match. Free-function form gives the same 9; perm_auto --targeted (134 candidates) found nothing, and perm_auto cannot locate a C++ member body by mangled name or Class::name (tool limit). Check name: ?clear_unbound@EngUbSet@@QAAXXZ=0x88201f48, context pp1_pool_primer.c only. */
/* Swing_DLL.xex 0x88201F48: walks the owner's named entries; for every name other than the two
   reserved ones (lbl_880E9B38, lbl_880E9B48) that has no equal-named node in this object's list
   (+0x20, refcounted strings: length at -0xC, then memcmp), clears the entry target's flag +0xAB. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;

extern "C" u8 ts4_cstr_differs_8817E0D0(void *s, const char *t);
extern "C" int fn_885630C0(const char *a, const char *b, int n);
extern "C" char lbl_880E9B38[];
extern "C" char lbl_880E9B48[];

struct EngRcStr {
    char *p;
    int length() const { return ((int *)p)[-3]; }
    bool operator==(const EngRcStr &o) const
    {
        if (length() != o.length())
            return false;
        return fn_885630C0(p, o.p, length()) == 0;
    }
};

struct EngUbNode {
    EngUbNode *next;
    u8 pad4[0x30];
    EngRcStr name;
};

struct EngUbList {
    u8 pad0[0x14];
    EngUbNode *head;
};

#pragma pack(push, 4)
/* {list, node} iterator; copied as one doubleword */
union EngUbIter {
    struct { EngUbList *list; EngUbNode *node; } s;
    u64 q;
    EngUbIter() {}
    EngUbIter(const EngUbIter &o) { q = ((const volatile EngUbIter &)o).q; }
};
#pragma pack(pop)

struct EngUbTarget {
    u8 pad0[0xab];
    u8 bound;
};

struct EngUbEntry {
    EngUbEntry *next;
    u32 f4;
    EngRcStr name;
    u32 fc;
    EngUbTarget *target;
};

struct EngUbOwner {
    u8 pad0[0x14];
    EngUbEntry *first;
};

struct EngUbSet {
    u8 pad0[0x10];
    EngUbOwner *owner;
    u8 pad14[0xc];
    EngUbList list;

    EngUbIter begin()
    {
        EngUbIter it;
        EngUbNode *h = list.head;
        it.s.list = &list;
        it.s.node = h;
        return it;
    }
    void clear_unbound();
};

void EngUbSet::clear_unbound()
{
    EngUbEntry *e;
    for (e = owner->first; e; e = e->next) {
        if (ts4_cstr_differs_8817E0D0(&e->name, lbl_880E9B38) && ts4_cstr_differs_8817E0D0(&e->name, lbl_880E9B48)) {
            EngUbIter tmp = begin();
            EngUbIter it(tmp);
            EngUbNode *n = tmp.s.node;
            if (n) {
                n = ((volatile EngUbIter *)&it)->s.node;
                do {
                    if (n->name == e->name)
                        break;
                    n = n->next;
                } while (n);
            }
            if (!n)
                e->target->bound = 0;
        }
    }
}
