/* Bound-callback registration (0x88181018, 0x881E1E50, 0x88214CE0).
   A 24-byte callback record { 16-byte inline payload, target object, getter }
   is built on the stack and handed by address (as a copy) to fn_88181CC8. With
   a target the 4-byte payload is copied byte by byte and the rest of the
   payload is zeroed; without one only the first payload word is cleared.
   Verified byte-exact (nmo28) with:
     TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
       src/xbox360/q5s_nmo28_nm_bind_callback.c <fn>=<addr> --flags /Oc
   Levers: the unrolled lbz/stb x4 + stbu loop come from two plain byte loops
   (0..4 copy, 4..16 zero); the payload must be a local copy of the argument
   (taking the address of the parameter itself puts it in the caller's home
   slot); the lwzu/stwu x6 copy is a struct assignment to a second local. */
typedef unsigned int q5s_nmo28_cb_u32;

typedef struct Q5sNmo28Cb {
    unsigned char data[16];
    void *obj;
    void *fn;
} Q5sNmo28Cb;

#ifdef _MSC_VER
#define Q5S_NMO28_CB_INL static __forceinline
#else
#define Q5S_NMO28_CB_INL static inline __attribute__((unused))
#endif

extern q5s_nmo28_cb_u32 ts4_get_u32_off0_88185F60(void *p);
extern void fn_88181CC8(void *self, Q5sNmo28Cb *cb);
extern void fn_88907F00(void);
extern void fn_887BA3D8(void);

Q5S_NMO28_CB_INL void q5s_nmo28_cb_bind(void *self, void *obj, q5s_nmo28_cb_u32 arg)
{
    q5s_nmo28_cb_u32 val = arg;
    Q5sNmo28Cb cb, copy;
    cb.obj = obj;
    if (obj != 0) {
        q5s_nmo28_cb_u32 i;
        const unsigned char *src = (const unsigned char *)&val;
        for (i = 0; i < 4; i++)
            cb.data[i] = src[i];
        for (; i < 16; i++)
            cb.data[i] = 0;
    } else {
        *(q5s_nmo28_cb_u32 *)cb.data = 0;
    }
    cb.fn = (void *)ts4_get_u32_off0_88185F60;
    copy = cb;
    fn_88181CC8(self, &copy);
}

void ts4_bind_callback_u32_881E1E50(void *self, void *obj, q5s_nmo28_cb_u32 arg)
{
    q5s_nmo28_cb_bind(self, obj, arg);
}

void ts4_bind_callback_88907F00_88181018(void *self, void *obj)
{
    q5s_nmo28_cb_bind(self, obj, (q5s_nmo28_cb_u32)(unsigned long)fn_88907F00);
}

void ts4_bind_callback_887BA3D8_88214CE0(void *self, void *obj)
{
    q5s_nmo28_cb_bind(self, obj, (q5s_nmo28_cb_u32)(unsigned long)fn_887BA3D8);
}
