/* Swing_DLL.xex 0x881C6E30: destroy a script variant cell {next, owner, flags, count/value, items[]}.
 * flags & 0x40: inline array of `count` words at +0x10; else unless flags & 0x10: one value at +0x0C. By type
 * (flags & 0xF): 8/9 run the handler node when set, 10/11 release through 0x881A2570, 12 (scalar only) resets
 * the two Lua refs at +0x0C/+0x2C and pushes the cell on the free list lbl_88C6C2C4, 13 drops a reference when
 * set. Then flags = 0 and the owner (+4) goes to fn_881DA880.
 * Codegen notes:
 * - The scalar arms for types 10 and 11 are two separate `bl 0x881A2570` blocks; with one callee symbol cl merges
 *   them (3 instructions short), so the source called two functions the linker folded: the second is the ICF
 *   alias ts4_call_seq_u32_off0_881A2570_icf_b (spec "aliases"). The array arms stay separate with one symbol;
 *   types 8 and 9 share one scalar arm and have separate array loops.
 * - The free list head is addressed as an array element (`lbl_88C6C2C4[0]`); as a plain pointer global cl
 *   stores the new head before cell->next (2 off). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2dVariant { struct Q5f2dVariant *next; void *owner; u8 flags; char pad9[3]; u32 count; void *items[1]; } Q5f2dVariant;
extern Q5f2dVariant *lbl_88C6C2C4[];
extern void ts4_handler_run_node_881992A8(void *a, void *p);
extern void ts4_call_seq_u32_off0_881A2570(void *body);
extern void ts4_call_seq_u32_off0_881A2570_icf_b(void *body);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *p);
extern void ts4_lua_ref_reset_881B19A0(void *r);
extern void fn_881DA880(void *e);

void ts4_variant_destroy_881C6E30(Q5f2dVariant *v)
{
    if (v->flags & 0x40) {
        u32 n = v->count;
        void **items = v->items;
        u32 i;
        switch (v->flags & 0xf) {
        case 8:
            for (i = 0; i < n; i++)
                if (items[i] != 0) ts4_handler_run_node_881992A8(0, items[i]);
            break;
        case 9:
            for (i = 0; i < n; i++)
                if (items[i] != 0) ts4_handler_run_node_881992A8(0, items[i]);
            break;
        case 10:
            for (i = 0; i < n; i++)
                ts4_call_seq_u32_off0_881A2570(&items[i]);
            break;
        case 11:
            for (i = 0; i < n; i++)
                ts4_call_seq_u32_off0_881A2570(&items[i]);
            break;
        case 12:
            break;
        case 13:
            for (i = 0; i < n; i++)
                if (items[i] != 0) ts4_if_atomic_interlocked_dec_881876D0(items[i]);
            break;
        }
    } else if (!(v->flags & 0x10)) {
        void **p = (void **)&v->count;
        switch (v->flags & 0xf) {
        case 8:
        case 9:
            if (*p != 0) ts4_handler_run_node_881992A8(0, *p);
            break;
        case 10:
            ts4_call_seq_u32_off0_881A2570(p);
            break;
        case 11:
            ts4_call_seq_u32_off0_881A2570_icf_b(p);
            break;
        case 12:
            ts4_lua_ref_reset_881B19A0(p);
            ts4_lua_ref_reset_881B19A0(p + 8);
            v->next = lbl_88C6C2C4[0];
            lbl_88C6C2C4[0] = v;
            break;
        case 13:
            if (*p != 0) ts4_if_atomic_interlocked_dec_881876D0(*p);
            break;
        }
    }
    v->flags = 0;
    fn_881DA880(v->owner);
}
