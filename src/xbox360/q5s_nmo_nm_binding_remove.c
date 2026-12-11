/*
 * q5s nmo: binding set remove (Swing_DLL.xex 0x88912118).
 * Finds the first binding in the pointer vector at +0x14 whose owner, key and slot equal the arguments,
 * calls its virtual destroy(1), erases it from the vector and returns 1; returns 0 when none matches.
 * The key is a one-word struct: copying *key into a struct local before the compare gives the target's
 * `cmplw b->key, key` operand order (a scalar compare in either order gives the loads or the compare swapped).
 */
typedef unsigned int u32;
typedef struct Q5sNmoBind_Binding Q5sNmoBind_Binding;
typedef struct Q5sNmoBind_Vt { void (*destroy)(Q5sNmoBind_Binding *self, int flags); } Q5sNmoBind_Vt;
typedef struct Q5sNmoBind_Key { u32 h; } Q5sNmoBind_Key;
struct Q5sNmoBind_Binding { Q5sNmoBind_Vt *vt; u32 owner; Q5sNmoBind_Key key; u32 slot; };
typedef struct Q5sNmoBind_Vec { Q5sNmoBind_Binding **first; Q5sNmoBind_Binding **last; } Q5sNmoBind_Vec;
typedef struct Q5sNmoBind_Set { char pad[0x14]; Q5sNmoBind_Vec items; } Q5sNmoBind_Set;
extern Q5sNmoBind_Binding **ts4_vec_erase_one_881AAE10(Q5sNmoBind_Vec *v, Q5sNmoBind_Binding **it);

unsigned char ts4_binding_remove_88912118(Q5sNmoBind_Set *self, u32 owner, const Q5sNmoBind_Key *key, u32 slot)
{
    Q5sNmoBind_Binding **end = self->items.last;
    Q5sNmoBind_Vec *v = &self->items;
    Q5sNmoBind_Binding **it;
    unsigned char r = 0;
    for (it = v->first; it != end; it++) {
        Q5sNmoBind_Binding *b = *it;
        Q5sNmoBind_Key k;
        if (b->owner == owner && (k = *key, b->key.h == k.h) && b->slot == slot) {
            b->vt->destroy(b, 1);
            ts4_vec_erase_one_881AAE10(v, it);
            r = 1;
            break;
        }
    }
    return r;
}
