/* nearmiss: 6 off (plain and LTCG /Oc); 0x88703D18 cache registry entry 0xF5DD52E9 at +0x38.
 * Blocker: target materialises the id (lis r4/ori) and li r11,0 before the null test of
 * lbl_88D45B38; cl sinks the id into the call arm. Tried forceinline helpers (value/pointer/
 * struct key), inlined ts4_call_with_global_88618BB8, ternaries, C++, perm_auto (131 candidates).
 * 2026-12-01: the target sequence (id into r4, li r11,0, then the registry load and test) is the shape of
 * 0x88618BB8 (sm2_misc_k.c) inlined, but calling it on the LTCG route with sm2_misc_k.c as context gives the same
 * 6 off (cl still sinks the id); a by-value id whose address goes to an inner helper gives 6 or 14. */
typedef unsigned int u32;
extern void *lbl_88D45B38;
extern void *ts4_id_registry_find_88618998(void *reg, u32 id);
typedef struct O { char pad[0x38]; void *f38; } O;
void f(O *self)
{
    u32 id = 0xF5DD52E9;
    void *r = 0;
    void *reg = lbl_88D45B38;
    if (reg) r = ts4_id_registry_find_88618998(reg, id);
    self->f38 = r;
}
