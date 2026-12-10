/* q5f1r_anim: 0x886472C0. Parse an in-memory animation packfile (Media\Animation\AOD\<id>.hkx, docs/gameplay/df.md):
 * under the heap scope lock, give the clip a fresh empty byte buffer object (+0x08), wrap the file handle in a
 * stream reader, run the packfile loader and store the root's animation container (class 0x88CACC08) in clip+0x0C.
 * Codegen: the buffer's {data, count, cap} must be a member with its own constructor, or the data = 0 store is
 * scheduled first; the heap global is read once; the context must not hold ts4_get_u32_off0_8841EAC8 (fk_008.c),
 * or the loader result stays in a volatile register across it. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef unsigned int Q5f1rSize;
#else
typedef __SIZE_TYPE__ Q5f1rSize;
#endif

extern "C" { extern char lbl_88089574[]; }
inline void *operator new(Q5f1rSize, void *p) { return p; }
struct AnimScope;
struct AnimScopeVt { void (*s0)(AnimScope *); void (*lock)(AnimScope *); void (*unlock)(AnimScope *); };
struct AnimScope { AnimScopeVt *vt; void *heap; void *owner; };

struct AnimAllocHdr { u32 w0; u16 size; };
struct AnimBytes {
    void *data; int count; u32 cap;
    AnimBytes() : data(0), count(0), cap(0x80000000u) {}
};
struct AnimBufBase { void *vt; u16 size; short refs; AnimBufBase() { refs = 1; vt = lbl_88089574; } };
struct AnimBuf : AnimBufBase { AnimBytes bytes; };
struct AnimClip { u32 w0; u32 w4; AnimBuf *buf; void *anims; };

struct AnimReader {
    virtual void destroy(int flags);
};

struct Q5f1rSharedBase {
    u16 shared;                                  /* +0x04 */
    short refs;                                  /* +0x06 */
    Q5f1rSharedBase() { refs = 1; }
    virtual void destroy(int flags);
};

struct Ts4SharedHandle880DCE3C : Q5f1rSharedBase {
    u32 handle;                                  /* +0x08 */
    u8 active;                                   /* +0x0C */
    Ts4SharedHandle880DCE3C(u32 h, int) { active = 0; handle = h; }
    virtual void destroy(int flags);
};

extern "C" {
extern AnimScopeVt lbl_880F7AEC;
extern void *lbl_88D45B38;
extern u32 lbl_88C6CE84;
extern u32 lbl_88CACF08;
extern char lbl_88089574[];
extern char lbl_88CACC08[];
void *KeTlsGetValue(u32 index);
AnimAllocHdr *fn_8841A510(void *allocator, int size, int kind);
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *g);
void *ts4_id_registry_find_88618998(void *reg, u32 id);
AnimReader *ts4_if_call_seq_u32_off8_8841B2F0(void *mem, Q5f1rSharedBase *obj, int flags);
void *ts4_get_u32_lbl_88D26F84_884CE818(AnimBuf *buf, AnimReader *rd);
void *ts4_get_u32_off0_8841EAC8(void *cls);
void *fn_884CCC70(void *root, void *cls, void *prev);
void ts4_if_get_u32_off8_88890718(Ts4SharedHandle880DCE3C *h);
}

static inline void *anim_alloc(int n, int kind)
{
    void *a = KeTlsGetValue(lbl_88CACF08);
    return fn_8841A510(a, n, kind);
}

extern "C" void ts4_anim_hkx_parse_886472C0(u32 handle, AnimClip *clip)
{
    AnimScope lk;
    lk.vt = &lbl_880F7AEC;
    void *g = lbl_88D45B38;
    lk.heap = ts4_if_call_seq_fn_88883CD0_8860D250(g);
    lk.owner = ts4_id_registry_find_88618998(g, lbl_88C6CE84);
    lk.vt->lock(&lk);

    AnimAllocHdr *bm = (AnimAllocHdr *)anim_alloc(0x14, 6);
    bm->size = 0x14;
    AnimBuf *buf = new (bm) AnimBuf;
    clip->buf = buf;

    Ts4SharedHandle880DCE3C h(handle, 0);
    AnimAllocHdr *mem = (AnimAllocHdr *)anim_alloc(0x24, 0x1a);
    mem->size = 0x24;
    AnimReader *rd = ts4_if_call_seq_u32_off8_8841B2F0(mem, &h, 0x1000);
    void *root = ts4_get_u32_lbl_88D26F84_884CE818(buf, rd);
    clip->anims = 0;
    if (root) {
        void *c = fn_884CCC70(root, ts4_get_u32_off0_8841EAC8(lbl_88CACC08), 0);
        if (c)
            clip->anims = c;
    }
    if (rd)
        rd->destroy(1);
    ts4_if_get_u32_off8_88890718(&h);
    lk.vt->unlock(&lk);
}
