/* q5s nmo23: heap factories for the 0x98-byte key object (ball emitter base + vtable lbl_880DC930).
 * The derived ctor (0x888B0A70) is inlined; it ignores the base ctor's return value and LTCG uses the
 * base ctor model (cx34_ctx_af5c0.c, /Ob0) to keep self in r3 across the call. */
typedef unsigned int u32;
#define Q5S_NMO23_KO_U32(p, o) (*(u32 *)((char *)(p) + (o)))
extern void *lbl_88D45B38;
extern char lbl_880DC930[];
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 a3, u32 flags);
extern char *ts4_ball_emitter_ctor_888AF5C0(char *self);

static char *q5s_nmo23_key_obj_90_init(char *self)
{
    ts4_ball_emitter_ctor_888AF5C0(self);
    Q5S_NMO23_KO_U32(self, 0x90) = 0;
    Q5S_NMO23_KO_U32(self, 0) = (u32)(unsigned long)lbl_880DC930;
    return self;
}

/* 0x88189330: allocate with flags 2 */
char *ts4_create_key_obj_90_88189330(void)
{
    char *mem = (char *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x98, 4, 0, 2);
    if (mem)
        return q5s_nmo23_key_obj_90_init(mem);
    return 0;
}

/* 0x881893A0: allocate with flags 0 */
char *ts4_create_key_obj_90_881893A0(void)
{
    char *mem = (char *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x98, 4, 0, 0);
    if (mem)
        return q5s_nmo23_key_obj_90_init(mem);
    return 0;
}
