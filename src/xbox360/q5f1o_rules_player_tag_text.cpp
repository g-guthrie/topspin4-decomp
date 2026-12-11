/* Swing_DLL.xex 0x8886BFF0 (rules): fills `out` with the short tag text of a player.
 * Clears out, resolves the record source list, and when the session object (lbl_88D45A60) has
 * +0x1e4 set: looks up the player's record key, finds its 12-byte record, builds
 * prefix + record name, hashes it, fetches the localized wide name from service 0xE2AE8939,
 * narrows it, and when the derived string has length 3 assigns it to out.
 * Returns whether out is non-empty. Plain route (C++: the wide name is a by-value temporary with a
 * destructor). Stack notes: the strings are 12-byte objects, the key and the narrowed name share a
 * word, the handle and the concatenation copy share a slot (sibling scopes). */
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct Text { char *p; char *last; char *end; } Text;
typedef struct Handle12 { u32 a, b, c; } Handle12;
extern "C" void ts4_destroy_owned_object(void *obj);
struct WName {
    const u16 *p;
    u32 pad[2];
    ~WName() { ts4_destroy_owned_object((void *)p); }
};
typedef struct RelStr { int off; } RelStr; /* self-relative, -1 = none */
typedef struct Entry12 { u32 id; RelStr name; u32 b; } Entry12;
typedef struct Hold { char pad000[0x1e4]; int active; } Hold;
typedef struct RefHead { int len; int cap; int refs; } RefHead; /* in front of the characters */

extern "C" {
extern const char lbl_880DFD18[];
extern const char lbl_880DFE98[];
extern const char lbl_880C1320[];
extern Hold *lbl_88D45A60;
extern void *lbl_88D459E0;

extern void ts4_if_set_u32_off0_8862C0E8(Handle12 *out, const char *name);
extern void *ts4_glue_handle_resolve_alt_88923458(void *owner, Handle12 value, unsigned int size);
extern void fn_8883BE60(u32 *out, void *session, u32 player);
extern void ts4_pool_str8_ctor_8816D1A8(Text *t);
extern Entry12 *ts4_find_entry12_by_key_88866AA0(u32 *key, void *list);
extern void fn_8816CAA0(Text *t, const char *s);
typedef struct MgrRef { char *s; u32 pad[2]; } MgrRef;
extern void ts4_mgr_get_ref_881AA7A0(MgrRef *out);
extern void ts4_assign_formatted_text(Text *dst, const char *src);
extern Text *fn_88163300(Text *r, const Text *a, const Text *b);
extern void ts4_if_call_seq_u32_off0_8816D140(Text *dst, const Text *src);
extern void ts4_string_assign_string_88150600(Text *dst, const Text *src);
extern void ts4_destroy_owned_object(void *obj);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
typedef struct SvcId { u32 value; } SvcId;
extern void *ts4_find_service(SvcId id);
extern WName ts4_svc_wname_get_8861E118(void *svc, u32 hash);
extern void ts4_string_from_wide_default_owner_8819AC38(char **self, const u16 *src);
extern void ts4_get_fn_881519D0_8819AB68(char **out, const char *src);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);

}

static __inline const char *rel_str(RelStr *r, const char *def)
{
    return r->off != -1 ? (const char *)r + r->off : def;
}

extern "C" int fn_8886BFF0(u32 player, Text *out)
{
    void *list;
    if (out->p != out->last) {
        *out->p = 0;
        out->last = out->p;
    }
    {
        Handle12 h;
        ts4_if_set_u32_off0_8862C0E8(&h, lbl_880DFD18);
        list = ts4_glue_handle_resolve_alt_88923458((void *)(unsigned long)h.c, h, 0x40);
    }
    if (lbl_88D45A60->active != 0) {
        Text name;
        Entry12 *e;
        {
            u32 key;
            fn_8883BE60(&key, lbl_88D459E0, player);
            ts4_pool_str8_ctor_8816D1A8(&name);
            e = ts4_find_entry12_by_key_88866AA0(&key, list);
        }
        if (e != 0) {
            MgrRef ref;
            Text prefix;
            Text sum;
            char *tag;
            fn_8816CAA0(&name, rel_str(&e->name, lbl_880C1320));
            ts4_mgr_get_ref_881AA7A0(&ref);
            ts4_assign_formatted_text(&prefix, lbl_880DFE98);
            {
                Text full;
                ts4_if_call_seq_u32_off0_8816D140(&full, fn_88163300(&sum, &prefix, &name));
                ts4_string_assign_string_88150600(&name, &full);
                ts4_destroy_owned_object(full.p);
            }
            ts4_destroy_owned_object(sum.p);
            ts4_destroy_owned_object(prefix.p);
            {
                char *narrow;
                u32 hash = ts4_crc32_cstr_seed_88608590(0, name.p);
                SvcId sid;
                sid.value = 0xE2AE8939;
                void *svc = ts4_find_service(sid);
                ts4_string_from_wide_default_owner_8819AC38(&narrow, ts4_svc_wname_get_8861E118(svc, hash).p);
                if (((RefHead *)narrow)[-1].len != 0) {
                    ts4_get_fn_881519D0_8819AB68(&tag, narrow);
                    if (((RefHead *)tag)[-1].len == 3)
                        fn_8816CAA0(out, tag);
                    ts4_call_seq_u32_off0_8819AD80(&tag);
                }
                ts4_call_seq_u32_off0_8819AD80(&narrow);
            }
            ts4_call_seq_u32_off0_8819AD80(&ref.s);
        }
        ts4_destroy_owned_object(name.p);
    }
    return out->p != out->last;
}
