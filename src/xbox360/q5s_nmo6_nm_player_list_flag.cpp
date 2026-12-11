/* q5s nmo6: look a player up in GameDB:/GameDB/PlayerList (Swing_DLL.xex 0x8884C028), LTCG /Oc.
 * Walk the list children until the one whose 0xA830C4AF value equals *code; return whether its
 * 0x2CECF817 value is 0xBC2E7BB8. False when the list ends first.
 * Match notes: the first value lives in a block that ends before the compare (its slot 0x54 is reused by
 * the second value), and the second key is declared, not initialised, next to the first (slot 0x58). */
typedef unsigned int u32;

struct Q5sGluePl_It;
struct Q5sGluePl_Obj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11();
    virtual u32 Next(Q5sGluePl_It *it, u32 serial);   /* slot 12 (+0x30) */
};

#ifdef _MSC_VER
typedef int Q5sGluePl_PtrInt;
#else
typedef long Q5sGluePl_PtrInt;
#endif

/* 12-byte XData handle; the null handle is {0, 0xFFFFF, 0}. */
struct Q5sGluePl_Handle {
    Q5sGluePl_Obj *obj;
    u32 id;
    u32 x;
    Q5sGluePl_Handle() {}
    bool is_null() const { return (Q5sGluePl_PtrInt)obj == 0 || id == 0xFFFFF; }
};
struct Q5sGluePl_It {
    Q5sGluePl_Handle h;
    u32 serial;
    Q5sGluePl_It() { h.obj = 0; h.x = 0; h.id = 0xFFFFF; }
    void next() { serial = h.obj->Next(this, serial); }
};

extern "C" {
Q5sGluePl_Handle *ts4_if_set_u32_off0_8862C0E8(Q5sGluePl_Handle *out, const char *path);
void ts4_checked_handle_from_ref_8860FF08(Q5sGluePl_It *dst, const Q5sGluePl_Handle *src);
/* The three below return their result through a hidden first pointer. */
Q5sGluePl_Handle ts4_handle_forward_cached_8860FE90(Q5sGluePl_It *src);
Q5sGluePl_Handle ts4_handle_forward_88150770(Q5sGluePl_Handle *src, void *key);
struct Q5sGluePl_Val { u32 v; };
void ts4_xdata_get_u32_88169350(Q5sGluePl_Val *out, const Q5sGluePl_Handle &r);
extern const char lbl_880E055C[]; /* "GameDB:/GameDB/PlayerList" */
}

/* 0x8884C028 */
extern "C" bool ts4_glue_player_list_flag_8884C028(const u32 *code)
{
    bool result = false;
    Q5sGluePl_Handle root;
    ts4_if_set_u32_off0_8862C0E8(&root, lbl_880E055C);
    Q5sGluePl_It it;
    ts4_checked_handle_from_ref_8860FF08(&it, &root);
    for (;;) {
        if (ts4_handle_forward_cached_8860FE90(&it).is_null())
            break;
        Q5sGluePl_Handle cur = ts4_handle_forward_cached_8860FE90(&it);
        u32 k1 = 0xA830C4AF;
        u32 k2;
        u32 val;
        { Q5sGluePl_Val v;
          ts4_xdata_get_u32_88169350(&v, ts4_handle_forward_88150770(&cur, &k1)); val = v.v; }
        if (*code == val) {
            k2 = 0x2CECF817;
            Q5sGluePl_Val v2;
            ts4_xdata_get_u32_88169350(&v2, ts4_handle_forward_88150770(&cur, &k2));
            result = 0xBC2E7BB8 == v2.v;
            break;
        }
        it.next();
    }
    return result;
}
