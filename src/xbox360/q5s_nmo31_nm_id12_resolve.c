/* nmo31: build a 12-byte id (default {0, 0xFFFFF, 0}); when a source is given, fetch its id and resolve it through fn_887DBFD0 (mode -1 for "all"). __restrict on the out pointer loads the result words before storing (lever CZ). LTCG route, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo31Id_Id12 { u32 a; u32 b; u32 c; } Q5sNmo31Id_Id12;

extern Q5sNmo31Id_Id12 *ts4_if_set_u32_off0_8862C0E8(Q5sNmo31Id_Id12 *out, void *src);
extern Q5sNmo31Id_Id12 *fn_887DBFD0(Q5sNmo31Id_Id12 *out, Q5sNmo31Id_Id12 id, int mode, int flag);

Q5sNmo31Id_Id12 *ts4_id12_resolve_887DD110(Q5sNmo31Id_Id12 *__restrict out, void *src, u8 all, int flag)
{
    out->a = 0;
    out->c = 0;
    out->b = 0xFFFFFu;
    if (src) {
        Q5sNmo31Id_Id12 h;
        Q5sNmo31Id_Id12 tmp;
        ts4_if_set_u32_off0_8862C0E8(&h, src);
        *out = *fn_887DBFD0(&tmp, h, all ? -1 : 0, flag);
    }
    return out;
}
