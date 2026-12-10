/* nearmiss: size 0x20c vs 0x210, ~12 real diffs (perm not run); blockers: (1) target computes &ev_begin[i] twice (add r11 for the null test, add r4 again for the from_ref call), candidate CSEs it; (2) at the val null test the target has the late 'mr r11,r30' (direct || form) yet does not jump-thread the child-null path past it; the direct form threads (size 0x1f0), the 'u8 r = 0; if (..) r = 1' form used here keeps the structure but hoists the mr. LTCG, context: q5s_eng_handle_copy.cpp, flags(/Ob1):fam2_handle_forward.c, pp1_pool_primer.c, /Oc */
/* Swing_DLL.xex 0x8887C538 (ball, physics wrapper): clear last frame's contact event slots. For every live
 * handle in the body's event-slot vector (+0x144, 12-byte handles; GameDB:/GameDB/Physic/EventQueue children)
 * walk its children and write 0 to the byte value of each child's 0x0C3C8F59 member. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1sHandle { void **obj; u32 id; u32 extra; } Q5f1sHandle;
typedef struct Q5f1sIter { void **obj; u32 id; u32 extra; u32 serial; } Q5f1sIter;
typedef void (*Q5f1sFwdFn)(void *, Q5f1sHandle *, u32 *, Q5f1sHandle *);
typedef u8 *(*Q5f1sByteFn)(void *, Q5f1sHandle *, u32, u32);
typedef u32 (*Q5f1sNextFn)(void *, Q5f1sIter *, u32);
typedef u32 (*Q5f1sCacheFn)(void *, Q5f1sIter *, u32, Q5f1sHandle *);
typedef struct Q5f1sBody {
    char pad_000[0x144];
    Q5f1sHandle *ev_begin;     /* +0x144 */
    Q5f1sHandle *ev_end;       /* +0x148 */
} Q5f1sBody;

#define Q5F1S_VSLOT(OBJ, SLOT) ((*(void ***)(OBJ))[(SLOT) / 4])

void ts4_checked_handle_from_ref_8860FF08(Q5f1sIter *dst, const Q5f1sHandle *src);
Q5f1sHandle *ts4_handle_forward_cached_8860FE90(Q5f1sHandle *out, Q5f1sIter *src);

static __inline u8 q5f1s_is_null(const Q5f1sHandle *h)
{
    return h->obj == 0 || h->id == 0xFFFFF;
}

static __inline u8 q5f1s_live_check(const Q5f1sHandle *h)
{
    u8 r = 0;
    if (h->obj == 0 || h->id == 0xFFFFF)
        r = 1;
    return r;
}

static __inline Q5f1sHandle *q5f1s_member(Q5f1sHandle *out, Q5f1sHandle *src, u32 *key)
{
    out->obj = 0;
    out->extra = 0;
    out->id = 0xFFFFF;
    if (!q5f1s_is_null(src))
        ((Q5f1sFwdFn)Q5F1S_VSLOT(src->obj, 0x4c))(src->obj, src, key, out);
    return out;
}

static __inline Q5f1sHandle *q5f1s_cached(Q5f1sHandle *out, Q5f1sIter *src)
{
    out->obj = 0;
    out->extra = 0;
    out->id = 0xFFFFF;
    if (src->serial != 0xFFFFF)
        src->serial = ((Q5f1sCacheFn)Q5F1S_VSLOT(src->obj, 0x38))(src->obj, src, src->serial, out);
    return out;
}

void ts4_ball_body_clear_event_slots_8887C538(Q5f1sBody *self)
{
    int i;
    int n = (int)(self->ev_end - self->ev_begin);
    for (i = 0; i < n; i++) {
        if (!q5f1s_is_null(&self->ev_begin[i])) {
            Q5f1sIter it;
            Q5f1sHandle child;
            it.obj = 0;
            it.extra = 0;
            it.id = 0xFFFFF;
            ts4_checked_handle_from_ref_8860FF08(&it, &self->ev_begin[i]);
            ts4_handle_forward_cached_8860FE90(&child, &it);
            while (!q5f1s_is_null(&child)) {
                u32 key = 0x0C3C8F59;
                Q5f1sHandle val;
                Q5f1sHandle t;
                q5f1s_member(&val, &child, &key);
                if (!q5f1s_live_check(&val))
                    *((Q5f1sByteFn)Q5F1S_VSLOT(val.obj, 0x28))(val.obj, &val, val.id, 1) = 0;
                it.serial = ((Q5f1sNextFn)Q5F1S_VSLOT(it.obj, 0x30))(it.obj, &it, it.serial);
                child = *q5f1s_cached(&t, &it);
            }
        }
    }
}
