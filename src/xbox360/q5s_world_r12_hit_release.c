/* 0x888CDC48: world hit-slot sweep. Walks the self-relative list of 0x9C-byte slots reached through
 * the self-relative pointer at +0x88 of the owner. For each slot holding a body id it looks the body
 * up in the world scene (lbl_88D4592C) and, when found, releases the hit handle; a slot whose
 * `one_shot` byte (+0x98) is set then drops its id.
 * Plain route, /Oc (the LTCG route hoists the scene load above the result stores). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Q5sWorldHitRel_Result { u32 kind, tag, id; void *body; void *link; void *handle; } Q5sWorldHitRel_Result;
typedef struct Q5sWorldHitRel_Slot {
    char pad_00[8];
    u32 body_id;       /* +0x08 */
    char pad_0c[0x8c];
    u8 one_shot;       /* +0x98 */
    char pad_99[3];
} Q5sWorldHitRel_Slot; /* 0x9C */
typedef struct Q5sWorldHitRel_List { int off; int count; } Q5sWorldHitRel_List;
typedef struct Q5sWorldHitRel_Owner {
    char pad_00[0x88];
    int list_rel;      /* +0x88 self-relative offset of the list header, -1 = none */
} Q5sWorldHitRel_Owner;

extern void *lbl_88D4592C;
extern u8 ts4_world_find_body_hit(void *scene, u32 id, Q5sWorldHitRel_Result *out);
extern void ts4_if_get_u32_off5c_888C6FE0(void *handle);

static __forceinline Q5sWorldHitRel_Slot *q5s_hit_rel_end(Q5sWorldHitRel_List *a)
{
    Q5sWorldHitRel_Slot *e = 0;
    if (a->off != -1) e = (Q5sWorldHitRel_Slot *)((char *)a + (a->count * 0x9c + a->off));
    return e;
}
static __forceinline Q5sWorldHitRel_Slot *q5s_hit_rel_begin(Q5sWorldHitRel_List *a)
{
    Q5sWorldHitRel_Slot *b = 0;
    if (a->off != -1) b = (Q5sWorldHitRel_Slot *)((char *)a + a->off);
    return b;
}

static __forceinline void *q5s_hit_rel_get(int *p) { return (char *)p + *p; }

/* Inlined copy of the 0x888CCE88 body: look the body up and release the hit handle. */
static __forceinline void q5s_hit_rel_release(void *scene, u32 id)
{
    Q5sWorldHitRel_Result r;
    r.kind = 0; r.tag = 0; r.id = 0; r.body = 0; r.link = 0; r.handle = 0;
    if (ts4_world_find_body_hit(scene, id, &r))
        ts4_if_get_u32_off5c_888C6FE0(r.handle);
}

/* Swing_DLL.xex 0x888CDC48 */
void ts4_world_hit_slots_release_888CDC48(Q5sWorldHitRel_Owner *self)
{
    if (self->list_rel != -1) {
        Q5sWorldHitRel_List *l = (Q5sWorldHitRel_List *)q5s_hit_rel_get(&self->list_rel);
        Q5sWorldHitRel_Slot *end = q5s_hit_rel_end(l);
        Q5sWorldHitRel_Slot *it = q5s_hit_rel_begin(l);
        if (end != it) {
            do {
                if (it->body_id) {
                    q5s_hit_rel_release(lbl_88D4592C, it->body_id);
                    if (it->one_shot)
                        it->body_id = 0;
                }
                it++;
            } while (it != end);
        }
    }
}
