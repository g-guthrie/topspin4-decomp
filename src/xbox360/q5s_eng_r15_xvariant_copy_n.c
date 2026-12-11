/* Q5S eng r15: copy n tagged script variants (0x38 bytes each) with the per-type assignment (see ts4_xvariant_assign_881C6168) inlined; plain route, /Oc. The loop takes a copy of dst, then decrements n and advances dst before the body. */
typedef unsigned int u32;

void ts4_if_call_seq_u32_off0_8819B0C8(void *dst, const void *src);   /* string assign */
void ts4_if_call_seq_u32_off0_8819C190(void *dst, const void *src);   /* wide string assign */
void ts4_lua_ref_reset_881B19A0(void *ref);
void ts4_lua_ref_attach_881B18E0(void *ref, u32 a, const void *b);

typedef struct Q5sEngXvcRef { u32 w[6]; u32 x18; u32 pad[1]; } Q5sEngXvcRef;
typedef struct Q5sEngXvc {
    int type;                                    /* +0x0 1 word, 2/5 string, 3 wstring, 4 double, 6 lua ref */
    u32 pad_04;
    union { u32 w; double d; } v;                /* +0x8 */
    u32 str;                                     /* +0x10 */
    u32 wstr;                                    /* +0x14 */
    Q5sEngXvcRef luaref;                         /* +0x18 */
} Q5sEngXvc;

static __inline void q5s_eng_xvc_ref_assign(Q5sEngXvcRef *d, const Q5sEngXvcRef *s)
{
    ts4_lua_ref_reset_881B19A0(d);
    ts4_lua_ref_attach_881B18E0(d, s->x18, &s->w[2]);
}

static __inline Q5sEngXvc *q5s_eng_xvc_assign(Q5sEngXvc *d, const Q5sEngXvc *s)
{
    int t = s->type;
    d->type = t;
    switch (t) {
    case 1:
        d->v.w = s->v.w;
        break;
    case 2:
    case 5:
        ts4_if_call_seq_u32_off0_8819B0C8(&d->str, &s->str);
        break;
    case 3:
        ts4_if_call_seq_u32_off0_8819C190(&d->wstr, &s->wstr);
        break;
    case 4:
        d->v.d = s->v.d;
        break;
    case 6:
        q5s_eng_xvc_ref_assign(&d->luaref, &s->luaref);
        break;
    }
    return d;
}

/* 0x881C6808 */
void ts4_xvariant_copy_n_881C6808(Q5sEngXvc *d, const Q5sEngXvc *s, u32 n)
{
    for (; n != 0; ++s) {
        Q5sEngXvc *c = d;
        --n;
        ++d;
        q5s_eng_xvc_assign(c, s);
    }
}
