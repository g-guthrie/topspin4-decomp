/* nearmiss: 4 off (perm best 4); LTCG /Oc, contexts flags(/Ob1):flags(/O1):fk2_o1_000.c flags(/Ob1):q5s_eng_crc.c me_ts4_vector_grow_append_881ADED8.c pp1_pool_primer.c; two adjacent swaps in the push_back (lwz cap/end order, stw 0x60 vs cmplw) */
/* Q5 F1l: Swing_DLL.xex 0x88637F10 (eng): take a reference on the named bank. Under the lock at +0x84, an entry with
 * the same name hash in the vector at +0x24 just gets its count raised; otherwise (when the system at +0x20 is up)
 * the bank is loaded, optionally its sub-object lbl_880F637C is fetched and switched to mode 2, and a new
 * {object, hash, 1} entry is appended; a pending count then triggers the lbl_880F6384 query and its consumer. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f1lLock {
    virtual void v0();
    virtual void Lock();
    virtual void Unlock();
};
struct Q5f1lSub {
    virtual void v0();
    virtual void set_mode(u32 mode, u32 on);
};
struct Q5f1lBank {
    virtual void v0();
    virtual void v1();
    virtual void get_sub(const char *name, u32 create, Q5f1lSub **out);
};
struct Q5f1lBankRef {
    Q5f1lBank *bank; u32 hash; u32 refs;
    Q5f1lBankRef(Q5f1lBank *b, u32 h) : bank(b), hash(h), refs(1) {}
};
struct Q5f1lBankVec;
extern "C" void ts4_vector_grow_append_881ADED8(Q5f1lBankVec *v, Q5f1lBankRef *where, const Q5f1lBankRef *val);
struct Q5f1lBankVec {
    Q5f1lBankRef *begin;
    Q5f1lBankRef *end;
    Q5f1lBankRef *cap;
    u32 size() const { return end - begin; }
    Q5f1lBankRef &operator[](u32 i) { return begin[i]; }
    void push_back(const Q5f1lBankRef &r)
    {
        if (end != cap) {
            if (end) *end = r;
            end++;
        } else {
            ts4_vector_grow_append_881ADED8(this, end, &r);
        }
    }
};
struct Q5f1lBankMgr {
    char pad0[0x20];
    void *system;
    Q5f1lBankVec refs;
    char pad30[0x3C];
    u8 ready;
    char pad6d[0x17];
    Q5f1lLock lock;
};
extern "C" char lbl_880F637C[];
extern "C" char lbl_880F6384[];
extern "C" u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern "C" void ts4_if_get_fn_883D0668_883C6540(void *sys, const char *name, u32 mode, Q5f1lBank **out);
extern "C" void ts4_if_get_fn_883D0668_883C6690(void *sys, int *count);
extern "C" void ts4_if_get_fn_883D0668_883C6640(void *sys, const char *name, char *out, u32 flags);
extern "C" void ts4_if_get_fn_883D0668_883C65F0(void *sys, char *item);

extern "C" void ts4_bank_mgr_acquire_88637F10(Q5f1lBankMgr *self, const char *name, bool with_sub)
{
    self->lock.Lock();
    u32 hash = ts4_crc32_cstr_seed_88608590(0, name);
    u32 n = self->refs.size();
    for (u32 i = 0; i < n; i++) {
        Q5f1lBankRef &e = self->refs[i];
        if (e.hash == hash) {
            e.refs++;
            self->lock.Unlock();
            return;
        }
    }
    Q5f1lBank *bank = 0;
    if (self->ready) {
        ts4_if_get_fn_883D0668_883C6540(self->system, name, 0, &bank);
        if (with_sub) {
            Q5f1lSub *sub = 0;
            if (bank) {
                bank->get_sub(lbl_880F637C, 1, &sub);
                sub->set_mode(2, 1);
            }
        }
        if (bank) {
            self->refs.push_back(Q5f1lBankRef(bank, ts4_crc32_cstr_seed_88608590(0, name)));
            int count = 0;
            ts4_if_get_fn_883D0668_883C6690(self->system, &count);
            if (count > 0) {
                char item[0x80];
                ts4_if_get_fn_883D0668_883C6640(self->system, lbl_880F6384, item, 0);
                ts4_if_get_fn_883D0668_883C65F0(self->system, item);
            }
        }
    }
    self->lock.Unlock();
}
