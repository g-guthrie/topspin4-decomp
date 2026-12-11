/* Swing_DLL.xex 0x88600D88, 0x88604150, 0x88603EF0: objects made from serialised {u16 type, u16 sub, u32 extra} keys
 * (XData family, see q5s_nmo3_nm_xdata_span.c).
 * 0x88600D88 makes one object from a blob: the key picks the class through ts4_make_by_key_889BD910, vtable slot 3
 * loads the payload (blob + 8, size - 8 by pointer); a false load releases the object through fn_889BD8B0.
 * 0x88604150 reads a counted vector of such objects: the count (if 4 bytes remain), a reserve of the u32 vector, then
 * per entry the key, the object, its payload, and the step key.extra + 8.
 * Lever: the key-maker is declared here with u16 parameters; with the u32 parameters of its definition
 * (cx43_k.c) the two lhz argument loads come out in the other order and the size - 8 register moves (r8 vs r10).
 * Route: LTCG (/Oc), context pp1_pool_primer.c. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Q5sNmo3OvKey { u16 type; u16 sub; u32 extra; } Q5sNmo3OvKey;
typedef struct Q5sNmo3OvObj Q5sNmo3OvObj;
typedef struct Q5sNmo3OvObjVt {
    void *slot[3];
    u8 (*load)(Q5sNmo3OvObj *self, const void *data, u32 *size); /* slot 3 */
} Q5sNmo3OvObjVt;
struct Q5sNmo3OvObj { Q5sNmo3OvObjVt *vt; };
typedef struct Q5sNmo3OvVec { u8 pad[0xc]; u32 count; u32 capacity; Q5sNmo3OvObj **data; } Q5sNmo3OvVec;

extern Q5sNmo3OvObj *ts4_make_by_key_889BD910(u16 type, u16 sub);
extern void fn_889BD8B0(Q5sNmo3OvObj *o);
extern u8 ts4_u32vec_reserve_88604080(Q5sNmo3OvVec *v, u32 n);

/* Swing_DLL.xex 0x88600D88 */
Q5sNmo3OvObj *ts4_obj_from_blob_88600D88(Q5sNmo3OvKey *b, u32 size)
{
    Q5sNmo3OvKey k = *b;
    Q5sNmo3OvObj *o = ts4_make_by_key_889BD910(k.type, k.sub);
    u32 n = size - 8;
    if (o && !o->vt->load(o, b + 1, &n)) {
        fn_889BD8B0(o);
        o = 0;
    }
    return o;
}

/* Swing_DLL.xex 0x88604150 */
u8 ts4_objvec_read_88604150(Q5sNmo3OvVec *v, const u8 *b, u32 *size)
{
    u32 i;
    if (*size >= 4) {
        v->count = *(const u32 *)b;
        *size -= 4;
    }
    if (v->count != 0 && !ts4_u32vec_reserve_88604080(v, v->count))
        return 0;
    b += 4;
    for (i = 0; i < v->count; i++) {
        Q5sNmo3OvKey k = *(const Q5sNmo3OvKey *)b;
        Q5sNmo3OvObj *o = ts4_make_by_key_889BD910(k.type, k.sub);
        *size -= 8;
        if (o == 0)
            return 0;
        if (!o->vt->load(o, b + 8, size))
            return 0;
        v->data[i] = o;
        b += k.extra + 8;
    }
    return 1;
}

/* Bounds-checked u32 read: fails when fewer than 4 bytes remain, else stores and consumes 4. */
static int q5s_nmo3_ov_read_u32(u32 *out, const u8 *p, u32 *n)
{
    if (*n < 4)
        return 0;
    *out = *(const u32 *)p;
    *n -= 4;
    return 1;
}

/* Swing_DLL.xex 0x88603EF0: read the u32 count field (+0xc). Open-coding the check gives `mr r11,r3` with
 * `li r3,1` hoisted above the store; the helper plus `if (!..) return 0; return 1;` keeps the target order. */
u32 ts4_read_u32_count_88603EF0(Q5sNmo3OvVec *v, const u8 *src, u32 *rem)
{
    if (!q5s_nmo3_ov_read_u32(&v->count, src, rem))
        return 0;
    return 1;
}
