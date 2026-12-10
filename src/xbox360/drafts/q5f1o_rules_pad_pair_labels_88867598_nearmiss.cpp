/* nearmiss: 35 off (perm best 35, 255 candidates); instruction sequence and control flow are right, plain route.
 * Blockers, registers/frame only: (1) frame 0x100 vs 0xe0: the target has 0x20 unexplained bytes below `stars`
 * (locals at 0x70 stars, 0x80/0x90 temporaries, 0xa0 the 16-byte unused string ref, 0xb0 buf; the candidate has the same
 * order starting at 0x50); (2) `first` is r31 and svc/root r30 in the target (candidate: svc/root r31, first r30);
 * (3) loop temps: target end r10 / entry r9, candidate end r9 / entry r10 (a std::find-style helper with by-value
 * iterators plus an `it != last` recheck gets these right but adds the recheck).
 * Tried: break-in-loop, cached end, iterator class, find helper returning entry / container / iterator, assign via member,
 * hash in a local. Callee names: ts4_loop_call_seq_u16_off0_881AAFF8 is the wide-string compare. */
/* Swing_DLL.xex 0x88867598 (rules): fills two wide strings with the localized labels of two fixed
 * text ids (looked up through service 0xE2AE8939), then, when the session list holds an entry in
 * state 1 with a live record container, replaces each label that still equals the "****"
 * placeholder by the record's stored name (root +0x1198 / +0x11b8). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
extern "C" {
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
struct StrOwner { virtual void v0(); virtual void v1(); virtual void release(void *rep); };
struct StrRep { StrOwner *owner; int length; int capacity; volatile long refs; };
struct WRef;
extern void ts4_mgr_get_ref_881AA7A0(WRef *out);
extern void ts4_destroy_owned_object(void *p);
extern void *ts4_find_service(u32 id);
extern int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void ts4_wstring_assign_881AAE70(void *dst, void *src);
extern void *ts4_loop_call_seq_u16_off0_881AAFF8(void *s, const u16 *text);
extern void ts4_wstring_assign_cstr_881AAF10(void *dst, const u16 *s);
extern const char lbl_880DFE50[];
extern const char lbl_880DFE70[];
}
struct WRef {
    char *p;
    u32 pad[3];
    WRef() { ts4_mgr_get_ref_881AA7A0(this); }
    ~WRef() {
        StrRep *rep = (StrRep *)(p - 0x10);
        if (_InterlockedDecrement(&rep->refs) == 0)
            rep->owner->release(rep);
    }
};
struct WName {
    void *p;
    u32 w[3];
    ~WName() { ts4_destroy_owned_object(p); }
};
extern "C" WName ts4_svc_wname_get_8861E118(void *svc, u32 name);
struct Container {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual char *root(u32 index);
};
struct Entry { u8 p0[0x8c]; Container *records; u8 p90[0xf4]; int state; };
struct It {
    Entry **p;
    It(Entry **q) : p(q) {}
    Entry *operator*() const { return *p; }
    It &operator++() { ++p; return *this; }
    bool operator!=(const It &o) const { return p != o.p; }
};
struct Session {
    u8 p0[0x20]; Entry **begin; Entry **end;
    It first() { return It(begin); }
    It last() { return It(end); }
};
static inline Container *find_records(It first, It last, int state)
{
    for (; first != last; ++first)
        if ((*first)->state == state)
            return (*first)->records;
    return 0;
}

extern "C" Session *lbl_88D459E0;

extern "C" void ts4_rules_pad_pair_labels_88867598(void *first, void *second)
{
    WRef unused;
    char buf[0x28];
    void *svc = ts4_find_service(0xE2AE8939u);
    ts4_format_text(buf, 0x28, lbl_880DFE50, 1);
    ts4_wstring_assign_881AAE70(first, &ts4_svc_wname_get_8861E118(svc, ts4_crc32_cstr_seed_88608590(0, buf)));
    ts4_format_text(buf, 0x28, lbl_880DFE70, 1);
    ts4_wstring_assign_881AAE70(second, &ts4_svc_wname_get_8861E118(svc, ts4_crc32_cstr_seed_88608590(0, buf)));
    Session *g = lbl_88D459E0;
    Container *c = find_records(g->first(), g->last(), 1);
    if (c) {
        char *root = c->root(0);
        u16 stars[5];
        stars[0] = '*';
        stars[1] = '*';
        stars[2] = '*';
        stars[3] = '*';
        stars[4] = 0;
        if (!ts4_loop_call_seq_u16_off0_881AAFF8(first, stars))
            ts4_wstring_assign_cstr_881AAF10(first, (u16 *)(root + 0x1198));
        if (!ts4_loop_call_seq_u16_off0_881AAFF8(second, stars))
            ts4_wstring_assign_cstr_881AAF10(second, (u16 *)(root + 0x11b8));
    }
}
