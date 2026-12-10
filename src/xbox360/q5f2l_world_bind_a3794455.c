/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - world: named binding registration.
 * Byte-matched with tools/fn_check.py (/Oc). Replaces the equivalence-tier copy
 * ts4_bind_A3794455_888DA428 in eq_q5_gameplay_small_f.c. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5f2lName { void *owned; u32 w[3]; } Q5f2lName;
typedef struct Q5f2lKey { u32 w[4]; } Q5f2lKey;
typedef struct Q5f2lInner { char p[0x20]; void *scope; } Q5f2lInner;
typedef struct Q5f2lOuter { char p[0x20]; Q5f2lInner *inner; } Q5f2lOuter;
/* One-member value classes. Passing the constants as by-value class temporaries (built
 * right to left before the key call) is what keeps them in r26..r31 across that call. */
typedef struct Q5f2lWord { u32 v; } Q5f2lWord;
typedef struct Q5f2lCallback { void (*fn)(void); } Q5f2lCallback;
typedef struct Q5f2lFlag { u8 v; } Q5f2lFlag;

extern void ts4_svc_wname_get_8861E118(Q5f2lName *out, void *scope, Q5f2lWord hash);
extern void *ts4_if_call_seq_u32_off0_882823E0(Q5f2lKey *out, Q5f2lName *name);
extern void fn_88625EA8(Q5f2lInner *inner, void *key, Q5f2lWord hash, void *arg, Q5f2lWord a5,
                        Q5f2lWord a6, Q5f2lCallback cb, Q5f2lWord a8, Q5f2lFlag a9);
extern void ts4_noop_881B3360(void);
extern void ts4_destroy_owned_object(void *p);

/* Swing_DLL.xex 0x888DA428: bind hash 0xA3794455: resolve the name in the inner object's scope
 * (8861E118), build its key (882823E0) and register it with fn_88625EA8 together with the
 * caller's argument, mode 2 and the no-op callback; then free the name. Callers use the fn_ name. */
void fn_888DA428(Q5f2lOuter *self, void *arg)
{
    Q5f2lInner *inner = self->inner;
    Q5f2lName name;
    Q5f2lKey key;
    Q5f2lWord a5, a6, a8;
    Q5f2lCallback cb;
    Q5f2lFlag a9;
    Q5f2lWord id;
    id.v = 0xA3794455;
    ts4_svc_wname_get_8861E118(&name, inner->scope, id);
    a9.v = 0;
    a8.v = 0;
    cb.fn = ts4_noop_881B3360;
    a6.v = 2;
    a5.v = 0;
    fn_88625EA8(inner, ts4_if_call_seq_u32_off0_882823E0(&key, &name), id, arg, a5, a6, cb, a8, a9);
    ts4_destroy_owned_object(name.owned);
}
