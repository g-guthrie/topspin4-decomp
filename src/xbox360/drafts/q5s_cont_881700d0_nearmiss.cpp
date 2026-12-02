/* nearmiss: 28 off; blocker: stack temporaries only - code and registers match, but MSVC places the by-value iterator copies in 6 slots (frame 0xd0) where the target packs them into 4 (frame 0xc0: copy results land in i's own slot 0x50); variants (by-value/by-ref wrappers, named temporaries, i = copy(...), member size()) and perm_auto --targeted (298 candidates) did not change the layout.
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check.py <this> ts4_bitvec_insert_aux_881700D0=0x881700D0 --flags /Oc */
/* vector<bool>::_M_insert_aux(pos, x) (cont, r15). */
struct Q5sContBvBits { unsigned int *word; int bit; };
struct Q5sContBvRef {
    unsigned int *word;
    unsigned int mask;
    Q5sContBvRef(unsigned int *w, unsigned int m) : word(w), mask(m) {}
    Q5sContBvRef &operator=(bool v)
    {
        if (v) *word |= mask;
        else *word &= ~mask;
        return *this;
    }
};
struct Q5sContBvIter : Q5sContBvBits {
    Q5sContBvIter() {}
    Q5sContBvIter(const Q5sContBvIter &o) : Q5sContBvBits(o) {}
    Q5sContBvIter(unsigned int *w, int b) { word = w; bit = b; }
    Q5sContBvIter &operator++()
    {
        if ((unsigned int)bit++ == 31) { bit = 0; ++word; }
        return *this;
    }
    Q5sContBvIter operator++(int)
    {
        Q5sContBvIter tmp = *this;
        ++*this;
        return tmp;
    }
    Q5sContBvRef operator*() const { return Q5sContBvRef(word, 1u << bit); }
};
static inline int operator-(const Q5sContBvIter &a, const Q5sContBvIter &b)
{
    return (int)(a.word - b.word) * 32 - b.bit + a.bit;
}
struct Q5sContBvVec {
    Q5sContBvIter start;          /* +0x00 */
    Q5sContBvIter finish;         /* +0x08 */
    unsigned int *end_of_storage; /* +0x10 */
    Q5sContBvIter begin() { return start; }
    Q5sContBvIter end() { return finish; }
    unsigned int size() { return end() - begin(); }
};

extern "C" Q5sContBvIter ts4_bit_iter_add_8816FE78(const Q5sContBvIter *src, int n);
extern "C" Q5sContBvIter ts4_bit_copy_backward_88170FB8(Q5sContBvIter first, Q5sContBvIter last, Q5sContBvIter dest);
extern "C" Q5sContBvIter ts4_bit_copy_88171960(Q5sContBvIter first, Q5sContBvIter last, Q5sContBvIter dest);
extern "C" unsigned int *ts4_if_call_seq_u32_lbl_88D45B38_88162340(void *alloc, unsigned int n);
extern "C" void ts4_destroy_owned_object(void *p);

static inline Q5sContBvIter q5s_cont_bv_copy(Q5sContBvIter first, Q5sContBvIter last, Q5sContBvIter result)
{
    return ts4_bit_copy_88171960(first, last, result);
}
static inline Q5sContBvIter q5s_cont_bv_copy_backward(Q5sContBvIter first, Q5sContBvIter last, Q5sContBvIter result)
{
    return ts4_bit_copy_backward_88170FB8(first, last, result);
}

/* 0x881700D0 */
extern "C" void ts4_bitvec_insert_aux_881700D0(Q5sContBvVec *v, Q5sContBvIter pos, bool x)
{
    if (v->finish.word != v->end_of_storage) {
        ts4_bit_copy_backward_88170FB8(pos, v->finish, ts4_bit_iter_add_8816FE78(&v->finish, 1));
        *pos = x;
        ++v->finish;
    } else {
        unsigned int len = v->size() ? 2 * v->size() : 32;
        unsigned int n = (len + 31) / 32;
        unsigned int *q = n ? ts4_if_call_seq_u32_lbl_88D45B38_88162340(&v->end_of_storage, n) : 0;
        Q5sContBvIter i = q5s_cont_bv_copy(v->begin(), pos, Q5sContBvIter(q, 0));
        *i++ = x;
        v->finish = q5s_cont_bv_copy(pos, v->end(), i);
        if (v->start.word) ts4_destroy_owned_object(v->start.word);
        v->end_of_storage = q + n;
        v->start = Q5sContBvIter(q, 0);
    }
}
