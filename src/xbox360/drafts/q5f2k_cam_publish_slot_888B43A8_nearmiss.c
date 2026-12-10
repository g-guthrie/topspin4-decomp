/* nearmiss: 66 off = one extra instruction (size 0x288 vs 0x284), rest is shift; perm not run.
 * Swing_DLL.xex 0x888B43A8 (cam): publish one of four camera values to the data tree unless the
 * global service's byte +0x274 is set. LTCG /Oc --auto-context.
 * Blocker (case 2 only): target keeps len = end - begin in r30 and emits `addi r6,r30,1` before the
 * allocation call and `addi r7,r30,1` for the copy call, with no widening instruction. Here
 * `len + 1` twice in any 32-bit spelling is CSE'd (addi r30; mr r6,r30; mr r7,r30), `(u64)len + 1`
 * adds `rldicl` (int: `extsw`), and a 64-bit len adds `clrrwi` for the 32-bit argument.
 * Everything else matches, including the stack layout: all 13 keys and 9 result handles are
 * function-scope locals declared in the order below (block-scope ones share slots). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct Q5f2kCpOut { u32 f0, f4, f8; } Q5f2kCpOut;
typedef struct Q5f2kCpIn { void *svc; u32 tag; } Q5f2kCpIn;
typedef struct Q5f2kCpObj { void **vt; } Q5f2kCpObj;
typedef void *(*Q5f2kCpSlot10)(Q5f2kCpObj *self, Q5f2kCpOut *arg, u32 a, u32 b);
typedef void (*Q5f2kCpSlot11)(Q5f2kCpObj *self, Q5f2kCpOut *arg, u32 a, const char *text, u64 n);
typedef struct Q5f2kCpGlobal { char pad[0x274]; u8 muted; } Q5f2kCpGlobal;
typedef struct Q5f2kCpSelf {
    char pad00[0x48];
    const char *name_begin;
    const char *name_end;
    char pad50[0x18];
    Q5f2kCpOut root_a;
    Q5f2kCpOut root_b;
    char pad80[0xc];
    u32 value0[4];
    u32 value1[4];
    u32 value2[2];
    u32 word;
} Q5f2kCpSelf;
extern Q5f2kCpGlobal *lbl_88D45B1C;
extern const u8 lbl_880CB15E;
extern void ts4_handle_forward_88610778(Q5f2kCpOut *out, Q5f2kCpOut *in, u32 *key);
extern void *ts4_init_range_and_run_service_opt_88164450(Q5f2kCpOut *out, Q5f2kCpIn *in, u32 *key, u32 count);
extern void *ts4_init_range_and_run_service_opt_88165D80(Q5f2kCpOut *out, Q5f2kCpIn *in, u32 *key, u32 count);
extern void *ts4_init_range_and_run_service_8816C8A0(Q5f2kCpOut *out, Q5f2kCpIn *in, u32 *key);
extern void *ts4_init_range_and_run_service_88165088(Q5f2kCpOut *out, Q5f2kCpIn *in, u32 *key);
extern void ts4_get_u32_off0_8822AFE8(Q5f2kCpOut *h, u32 *value);
extern void ts4_clone_byte_with_object_context(Q5f2kCpOut *p, const u8 *src);

void ts4_cam_publish_slot_888B43A8(Q5f2kCpSelf *self, u32 which)
{
    u32 k32, k33, k03, k02, k12, k24, k31, k22, k01, k21, k11, k23, k13;
    Q5f2kCpOut t31, t12, t21, t02, t22, t01, t23, t11, t32;
    Q5f2kCpOut o1;
    Q5f2kCpOut *p;
    if (lbl_88D45B1C->muted)
        return;
    switch (which) {
    case 0: {
        k01 = 0x4177D348u;
        ts4_handle_forward_88610778(&o1, &self->root_a, &k01);
        k02 = 0x81180FEDu;
        ts4_get_u32_off0_8822AFE8((Q5f2kCpOut *)ts4_init_range_and_run_service_8816C8A0(&t01, (Q5f2kCpIn *)&o1, &k02), self->value0);
        k03 = 0xB01F4F95u;
        p = (Q5f2kCpOut *)ts4_init_range_and_run_service_opt_88164450(&t02, (Q5f2kCpIn *)&o1, &k03, 0);
        ts4_clone_byte_with_object_context(p, &lbl_880CB15E);
        break; }
    case 1: {
        k11 = 0x4177D348u;
        ts4_handle_forward_88610778(&o1, &self->root_a, &k11);
        k12 = 0x81180FEDu;
        ts4_get_u32_off0_8822AFE8((Q5f2kCpOut *)ts4_init_range_and_run_service_8816C8A0(&t11, (Q5f2kCpIn *)&o1, &k12), self->value1);
        k13 = 0xB01F4F95u;
        p = (Q5f2kCpOut *)ts4_init_range_and_run_service_opt_88164450(&t12, (Q5f2kCpIn *)&o1, &k13, 0);
        ts4_clone_byte_with_object_context(p, &lbl_880CB15E);
        break; }
    case 2: {
        const char *begin;
        u32 len;
        k21 = 0x09A26178u;
        ts4_handle_forward_88610778(&o1, &self->root_b, &k21);
        k22 = 0x72926B09u;
        begin = self->name_begin;
        len = (u32)(self->name_end - begin);
        p = (Q5f2kCpOut *)ts4_init_range_and_run_service_opt_88165D80(&t21, (Q5f2kCpIn *)&o1, &k22, len + 1);
        ((Q5f2kCpSlot11)((Q5f2kCpObj *)(unsigned long)p->f0)->vt[11])((Q5f2kCpObj *)(unsigned long)p->f0, p, p->f4, begin, (u64)len + 1);
        k23 = 0x81180FEDu;
        ts4_get_u32_off0_8822AFE8((Q5f2kCpOut *)ts4_init_range_and_run_service_8816C8A0(&t22, (Q5f2kCpIn *)&o1, &k23), self->value2);
        k24 = 0xB01F4F95u;
        p = (Q5f2kCpOut *)ts4_init_range_and_run_service_opt_88164450(&t23, (Q5f2kCpIn *)&o1, &k24, 0);
        ts4_clone_byte_with_object_context(p, &lbl_880CB15E);
        break; }
    case 3: {
        k31 = 0x4C30A5E3u;
        ts4_handle_forward_88610778(&o1, &self->root_b, &k31);
        k32 = 0xB28B4AB7u;
        ts4_init_range_and_run_service_88165088(&t31, (Q5f2kCpIn *)&o1, &k32);
        *(u32 *)((Q5f2kCpSlot10)((Q5f2kCpObj *)(unsigned long)t31.f0)->vt[10])((Q5f2kCpObj *)(unsigned long)t31.f0, &t31, t31.f4, 4) = self->word;
        k33 = 0xB01F4F95u;
        p = (Q5f2kCpOut *)ts4_init_range_and_run_service_opt_88164450(&t32, (Q5f2kCpIn *)&o1, &k33, 0);
        ts4_clone_byte_with_object_context(p, &lbl_880CB15E);
        break; }
    }
}
