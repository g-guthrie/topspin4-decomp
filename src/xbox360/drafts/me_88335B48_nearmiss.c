/* nmo3 2026-12-02: still 2 off. Tried /Oc,/O1,/Os,/O2,/Ox; (StreamHdr*)impl+1 and (char*)impl+0x1c handle forms; r=0x19 result local (8 off); inverted early return; handle local before the op test; s->impl re-read (9 off); varargs op, 0-arg op (6 off), 1-int-arg op, 64-bit return; C++ pointer-to-member call (impl->handle.*impl->op)(a,b) (2 off) and member Stream2::Op (9 off). 0x88335B48 is in the plain middleware range (0x882A0000-0x885F4E48). */
/* nearmiss: 2 off (q5s 2026-11-24); concrete blocker: target emits `addi r3,impl,0x1c` before `mtctr`; siblings 88335B18/88335B78 (same shape) match with mtctr first, so the difference is outside this body (likely the op typedef/arg types). Tried C++ member Stream::Op, handle/fn locals, inline call helper, early-return/nested/ternary, 4 args, int-handle, float arg (6 off). */
/* 0x88335B48: If s->impl (+0x44) and its op at +0xa8 are set, tail-calls it with &impl->handle (+0x1c), args passed through; else 0x19. */
/* Near miss (agAH): 2 off: target puts addi r3 before mtctr (siblings 88335B18/88335B78 match with mtctr first); arity variants (0-3 args, int, u64) do not change the order. */
typedef int (*StreamOpFn)(void *handle, void *a, void *b);
typedef struct StreamImpl {
    char pad0[0x1c];
    char handle[0xa4 - 0x1c];
    StreamOpFn opA4;
    StreamOpFn opA8;
    StreamOpFn opAC;
} StreamImpl;
typedef struct Stream { char pad0[0x44]; StreamImpl *impl; } Stream;
int fn_88335B48(Stream *s, void *a, void *b)
{
    StreamImpl *impl = s->impl;
    if (impl != 0 && impl->opA8 != 0)
        return impl->opA8(impl->handle, a, b);
    return 0x19;
}
