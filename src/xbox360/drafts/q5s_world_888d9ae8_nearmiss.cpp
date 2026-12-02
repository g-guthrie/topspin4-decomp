/* nearmiss: 156 off, mostly stack offsets (0x888D9AE8, LTCG /Oc /DQV=1 /DNV=0; --include ts4_handle_forward_88610A48 ts4_handle_forward_88150770 ts4_checked_handle_from_ref_8860FF08 ts4_init_range_and_run_service_opt_881644F0 ts4_vector_realloc_insert_88280708; --context flags(/Ob1): fam2_handle_forward.c q5s_eng_handle_copy.cpp d2a_init_range_and_run_service_opt_88164450.c me_ts4_vector_realloc_insert_88280708.c + pp1_pool_primer.c); blocker: unknown inline shape of the loop test - the target materialises valid = (is_null == 0) with cntlzw/extrwi and then tests it (2 extra instructions), and its frame has 16 more bytes (an unused 12-byte handle slot at 0xC4 and distinct key slots 0x54..0x60); 20 forms of valid()/at_end()/is_valid(), with and without an empty-dtor temporary, all fold the negation into the branch */
/* 0x888D9AE8: recursively walk a handle's children (checked-handle iterator: current = vslot 14,
 * type = vslot 15, next = vslot 12); for every 0x6C246CFD child that has a 0x48866636 / 0x4E8B785F
 * value set its 0x1C7E2C8E value (created when missing) to 2 and append that value handle to the
 * collector's vector, then recurse into the child. */
typedef unsigned int u32;

struct Q5sWorldCollect_It;
struct Q5sWorldCollect_H;
struct Q5sWorldCollect_Val;
struct Q5sWorldCollect_Obj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual u32 *Value(Q5sWorldCollect_Val *h, u32 id, u32 size);                     /* slot 10 (+0x28) */
    virtual void s11();
    virtual u32 Next(Q5sWorldCollect_It *it, u32 serial);                           /* slot 12 (+0x30) */
    virtual void s13();
    virtual u32 Current(Q5sWorldCollect_It *it, u32 serial, Q5sWorldCollect_Val *out); /* slot 14 (+0x38) */
    virtual void Type(Q5sWorldCollect_It *it, u32 serial, u32 *out);                /* slot 15 (+0x3c) */
};

struct Q5sWorldCollect_Val {
    Q5sWorldCollect_Obj *obj;
    u32 id;
    u32 x;
    bool is_null() const { return obj == 0 || id == 0xFFFFF; }
    bool is_valid() const { return !is_null(); }
    unsigned char is_null8() const { return obj == 0 || id == 0xFFFFF; }
};
struct Q5sWorldCollect_H : Q5sWorldCollect_Val {
    Q5sWorldCollect_H() { obj = 0; x = 0; id = 0xFFFFF; }
};

struct Q5sWorldCollect_Tmp : Q5sWorldCollect_Val {
    Q5sWorldCollect_Tmp() { obj = 0; id = 0xFFFFF; x = 0; }
    ~Q5sWorldCollect_Tmp() {}
};

struct Q5sWorldCollect_It {
    Q5sWorldCollect_H h;
    u32 serial;
    Q5sWorldCollect_It() { serial = 0xFFFFF; }
    Q5sWorldCollect_H current()
    {
        Q5sWorldCollect_H r;
        if (serial != 0xFFFFF)
            serial = h.obj->Current(this, serial, &r);
        return r;
    }
    Q5sWorldCollect_Tmp peek()
    {
        Q5sWorldCollect_Tmp r;
        if (serial != 0xFFFFF)
            serial = h.obj->Current(this, serial, &r);
        return r;
    }
#if NV == 1
    bool valid() { return peek().is_null8() == 0; }
#elif NV == 5
    bool valid() { return 0 == peek().is_null(); }
#elif NV == 6
    bool valid() { return peek().is_null() ? false : true; }
#elif NV == 7
    bool valid() { return peek().is_null() == false; }
#elif NV == 8
    int valid() { return 0 == peek().is_null(); }
#elif NV == 2
    unsigned char valid() { return !peek().is_null(); }
#elif NV == 3
    bool at_end() { return peek().is_null(); }
    bool valid() { return !at_end(); }
#elif NV == 4
    bool valid() { Q5sWorldCollect_Val r = peek(); return !r.is_null(); }
#else
    bool valid() { return !peek().is_null(); }
#endif
    u32 type()
    {
        u32 t = 0;
        h.obj->Type(this, serial, &t);
        return t;
    }
    void next() { serial = h.obj->Next(this, serial); }
};

struct Q5sWorldCollect_Vec { void *alloc; Q5sWorldCollect_Val *last; Q5sWorldCollect_Val *cap; };
struct Q5sWorldCollect_Out {
    char pad0[0x18];
    Q5sWorldCollect_Vec items;
};

extern "C" {
void ts4_checked_handle_from_ref_8860FF08(Q5sWorldCollect_It *dst, const Q5sWorldCollect_Val *src);
Q5sWorldCollect_Val *ts4_handle_forward_88610A48(Q5sWorldCollect_Val *out, Q5sWorldCollect_Val *src, u32 *key);
Q5sWorldCollect_Val *ts4_handle_forward_88150770(Q5sWorldCollect_Val *out, Q5sWorldCollect_Val *src, u32 *key);
Q5sWorldCollect_Val *ts4_init_range_and_run_service_opt_881644F0(Q5sWorldCollect_Val *out, Q5sWorldCollect_Val *in, u32 *key, u32 count);
void ts4_vector_realloc_insert_88280708(Q5sWorldCollect_Vec *v, Q5sWorldCollect_Val *where, const Q5sWorldCollect_Val *val, u32 n, u32 one);
void ts4_world_collect_tagged_888D9AE8(void *self, Q5sWorldCollect_Val h, Q5sWorldCollect_Out *out);
}

static inline void q5s_world_collect_push(Q5sWorldCollect_Vec *v, const Q5sWorldCollect_Val &val)
{
    Q5sWorldCollect_Val *p = v->last;
    if (p != v->cap) {
        if (p) *p = val;
        v->last++;
    } else {
        ts4_vector_realloc_insert_88280708(v, p, &val, 1, 1);
    }
}

extern "C" void ts4_world_collect_tagged_888D9AE8(void *self, Q5sWorldCollect_Val h, Q5sWorldCollect_Out *out)
{
    Q5sWorldCollect_It it;
    ts4_checked_handle_from_ref_8860FF08(&it, &h);
#if QV == 1
    for (; !it.peek().is_null(); it.next()) {
#elif QV == 6
    for (; it.peek().is_valid(); it.next()) {
#elif QV == 7
    for (;;) {
        if (!it.peek().is_valid()) break;
#elif QV == 8
    for (;;) {
        if (it.peek().is_null() != true) {} else break;
#elif QV == 9
    for (;;) {
        Q5sWorldCollect_Tmp child = it.peek();
        if (!child.is_valid()) break;
#elif QV == 3
    for (;;) {
        if (!it.valid()) break;
#elif QV == 4
    for (;;) {
        bool ok = it.valid();
        if (ok == false) break;
#elif QV == 5
    bool ok;
    while ((ok = it.valid()) != false) {
#elif QV == 2
    while (it.valid()) {
#else
    for (; it.valid(); it.next()) {
#endif
        Q5sWorldCollect_H node = it.current();
        if (it.type() == 0x6C246CFD) {
            u32 k1 = 0x48866636;
            Q5sWorldCollect_Val a;
            ts4_handle_forward_88610A48(&a, &node, &k1);
            if (!a.is_null()) {
                u32 k2 = 0x4E8B785F;
                Q5sWorldCollect_Val b;
                ts4_handle_forward_88150770(&b, &a, &k2);
                if (!b.is_null()) {
                    u32 k3 = 0x1C7E2C8E;
                    Q5sWorldCollect_Val v;
                    ts4_handle_forward_88150770(&v, &node, &k3);
                    if (v.is_null()) {
                        u32 k4 = 0x1C7E2C8E;
                        Q5sWorldCollect_Val tmp;
                        v = *ts4_init_range_and_run_service_opt_881644F0(&tmp, &node, &k4, 0);
                    }
                    *v.obj->Value(&v, v.id, 4) = 2;
                    q5s_world_collect_push(&out->items, v);
                }
            }
        }
        ts4_world_collect_tagged_888D9AE8(self, node, out);
#if QV >= 2 && QV != 6
        it.next();
#endif
    }
}
