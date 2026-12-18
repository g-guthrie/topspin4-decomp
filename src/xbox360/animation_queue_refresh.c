typedef unsigned char ts4_u8;
typedef unsigned int ts4_u32;
struct Ts4GsState { ts4_u8 pad_000[0x38C]; ts4_u32 a; ts4_u8 pad_390[4]; volatile ts4_u32 context; };
struct Ts4GsPC { ts4_u8 pad_00[0x74]; struct Ts4GsState *state; };
struct Ts4GsKind { ts4_u32 hash; };
struct Ts4GsSelf {
    ts4_u8 pad_00[8]; ts4_u32 last_a; ts4_u32 last_context; ts4_u8 pad_10[8]; struct Ts4GsPC *pc;
    ts4_u8 pad_1c[4]; struct Ts4GsKind *kind;
};
void fn_886BEEE8(struct Ts4GsSelf *self, ts4_u8 mode);

#ifdef _MSC_VER
void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#endif

/* The second field carries the baseline/volley context. AnimationBehavior
 * ID 0x13F624D9 ignores changes for this request. The queue update can
 * itself change the state, so remember the pair only after it returns. */
void fn_886BF1C0(struct Ts4GsSelf *self)
{
    struct Ts4GsState *st = self->pc->state;
    ts4_u8 paired;
    if ((self->last_a == st->a && self->last_context == st->context) ||
        self->kind->hash == 0x13F624D9u)
        paired = 0;
    else
        paired = 1;
    fn_886BEEE8(self, paired);
    self->last_a = self->pc->state->a;
#ifdef _MSC_VER
    _ReadWriteBarrier();
#endif
    self->last_context = self->pc->state->context;
}
