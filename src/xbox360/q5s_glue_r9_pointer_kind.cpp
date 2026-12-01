/* q5s glue: classify a pointer by which of the five offset arrays of the
 * resource root (virtual slot 19 of the member at +0x1DC) contains it. */
typedef unsigned char u8;

struct Q5sGlueKind_Array {
    int offset;
    int count;
    int pad;
};

struct Q5sGlueKind_Root {
    char pad[0xc];
    Q5sGlueKind_Array arrays[5];
};

struct Q5sGlueKind_Res {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual Q5sGlueKind_Root *root(int index);
};

struct Q5sGlueKind_Self {
    char pad[0x1dc];
    Q5sGlueKind_Res res;
};

static inline const char *q5s_glue_kind_end(const Q5sGlueKind_Array *a, int stride)
{
    const char *result = 0;
    if (a->offset != -1) {
        result = (const char *)a + (a->count * stride + a->offset);
    }
    return result;
}

static inline bool q5s_glue_kind_has(const Q5sGlueKind_Array *a, const char *p, int stride)
{
    return q5s_glue_kind_end(a, stride) > p && p >= (const char *)a + a->offset;
}

int ts4_glue_pointer_kind_887EAD58(Q5sGlueKind_Self *self, const char *p)
{
    int r = 0;
    const Q5sGlueKind_Array *a = self->res.root(0)->arrays;
    if (q5s_glue_kind_has(&a[0], p, 4)) return 9;
    if (q5s_glue_kind_has(&a[1], p, 4)) return 2;
    if (q5s_glue_kind_has(&a[2], p, 4)) return 8;
    if (q5s_glue_kind_has(&a[3], p, 4)) return 3;
    if (q5s_glue_kind_has(&a[4], p, 1)) r = 1;
    return r;
}
