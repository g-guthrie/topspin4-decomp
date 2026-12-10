/* q5f1u_ball: 0x888807E8. Load the physics name-pair table for one set: build "<dir>\<18-char file name>", and
 * when the file service (+0x224 of the engine globals) has it, parse the packfile, take the root container's
 * name table (+0x2c: parent index halfwords +4, name pointers +0xc, count +0x10) and, for the service picked by
 * the CRC of `set`, push one (crc(name), crc(parent name)) pair per entry; entry 0 pairs with `root_name`. An
 * 8-character prefix (lbl_880DF720) is stripped from both names before hashing. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Q5f1uStr { char *first; char *last; char *cap; } Q5f1uStr;
typedef struct Q5f1uFiles Q5f1uFiles;
struct Q5f1uFilesVt { void *s[18]; u8 (*exists)(Q5f1uFiles *self, Q5f1uStr *path); };
struct Q5f1uFiles { struct Q5f1uFilesVt *vt; };
typedef struct Q5f1uEngine { u8 pad00[0x224]; Q5f1uFiles *files; } Q5f1uEngine;
typedef struct Q5f1uPack Q5f1uPack;
struct Q5f1uPackVt {
    void (*destroy)(Q5f1uPack *self, int flags);
    void *s1, *s2;
    void (*load)(Q5f1uPack *self, void *stream);
    void *s4;
    void *(*root)(Q5f1uPack *self, void *cls);
};
struct Q5f1uPack { struct Q5f1uPackVt *vt; };
typedef struct Q5f1uHolder { u32 w0; u32 w4; void *stream; } Q5f1uHolder;
typedef struct Q5f1uAllocHdr { u32 w0; u16 size; } Q5f1uAllocHdr;
typedef struct Q5f1uName { char *text; } Q5f1uName;
typedef struct Q5f1uNames { u32 w0; short *parent; u32 w8; Q5f1uName **name; int count; } Q5f1uNames;
typedef struct Q5f1uRoot { u8 pad00[0x2c]; Q5f1uNames *names; } Q5f1uRoot;

extern Q5f1uEngine *lbl_88D45B1C;
extern u32 lbl_88CACF08;
extern char lbl_880D2EFC[];
extern char lbl_880D4638[];
extern char lbl_880DF720[];
extern char lbl_88D26F54[];
extern char lbl_88CACE78[];

extern void ts4_assign_formatted_text(Q5f1uStr *dst, const char *text);
extern void ts4_string_append_range_8816C930(Q5f1uStr *self, const char *from, const char *to);
extern void *KeTlsGetValue(u32 index);
extern Q5f1uAllocHdr *fn_8841A510(void *allocator, int size, int kind);
extern Q5f1uPack *fn_884CB2C8(void *mem);
extern void fn_8841E4A0(Q5f1uHolder *self, const char *path);
extern void ts4_physic_data_update_version_888791E8(Q5f1uPack *pack);
extern void *ts4_get_u32_off0_8841EAC8(void *cls);
extern Q5f1uRoot *fn_884CCC70(void *root, void *cls, void *prev);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void *ts4_find_service(u32 id);
extern int ts4_find_sub_88162B48(Q5f1uStr *text, const char *sub, u32 start, u32 len);
extern void ts4_text_erase_88160798(Q5f1uStr *text, u32 start, u32 len);
extern void ts4_string_assign_string_88150600(Q5f1uStr *dst, Q5f1uStr *src);
extern void fn_8816CAA0(Q5f1uStr *str, const char *from);
extern void ts4_reltbl_push_pair_88801A00(void *svc, u32 *a, u32 *b);
extern void ts4_destroy_owned_object(void *p);
extern void ts4_ref_holder_dtor_8841DBA0(Q5f1uHolder *self);

#ifndef _MSC_VER
#define __forceinline __inline
#endif
static __forceinline void *q5f1u_alloc(int size, int kind)
{
    void *a = KeTlsGetValue(lbl_88CACF08);
    return fn_8841A510(a, size, kind);
}

static __forceinline void q5f1u_strip(Q5f1uStr *s)
{
    if (ts4_find_sub_88162B48(s, lbl_880DF720, 0, 8) != -1)
        ts4_text_erase_88160798(s, 0, 8);
}

void ts4_physic_pairs_load_888807E8(Q5f1uStr *dir, Q5f1uName *set, Q5f1uStr *root_name)
{
    Q5f1uFiles *files = lbl_88D45B1C->files;
    Q5f1uStr path;
    if (files == 0)
        return;
    ts4_assign_formatted_text(&path, dir->first);
    if ((u8)dir->last[-1] != '\\')
        ts4_string_append_range_8816C930(&path, lbl_880D2EFC, lbl_880D2EFC + 1);
    ts4_string_append_range_8816C930(&path, lbl_880D4638, lbl_880D4638 + 0x13);
    if (files->vt->exists(files, &path)) {
        Q5f1uAllocHdr *mem = (Q5f1uAllocHdr *)q5f1u_alloc(0x88, 6);
        struct Q5f1uPackVt *vt;
        Q5f1uPack *pack;
        Q5f1uHolder holder;
        Q5f1uRoot *c;
        void *root;
        mem->size = 0x88;
        pack = fn_884CB2C8(mem);
        fn_8841E4A0(&holder, path.first);
        pack->vt->load(pack, holder.stream);
        ts4_physic_data_update_version_888791E8(pack);
        vt = pack->vt;
        root = vt->root(pack, ts4_get_u32_off0_8841EAC8(lbl_88D26F54));
        c = fn_884CCC70(root, ts4_get_u32_off0_8841EAC8(lbl_88CACE78), 0);
        if (c != 0) {
            Q5f1uNames *t = c->names;
            if (t != 0) {
                u32 h = ts4_crc32_cstr_seed_88608590(0, set->text);
                u32 id = 0xb085dcf9u;
                void *svc;
                if (h == 0xe96ae92fu)
                    id = 0x855a50b8u;
                else if (h == 0x9e6dd9b9u)
                    id = 0x1c530102u;
                else if (h == 0x07648803u)
                    id = 0x6b543194u;
                else if (h == 0x7063b895u)
                    id = 0xf530a437u;
                svc = ts4_find_service(id);
                if (svc != 0) {
                    int n = t->count;
                    int i;
                    for (i = 0; i < n; i++) {
                        Q5f1uStr s;
                        u32 b, a;
                        ts4_assign_formatted_text(&s, t->name[i]->text);
                        q5f1u_strip(&s);
                        a = ts4_crc32_cstr_seed_88608590(0, s.first);
                        if (i == 0)
                            ts4_string_assign_string_88150600(&s, root_name);
                        else
                            fn_8816CAA0(&s, t->name[t->parent[i]]->text);
                        q5f1u_strip(&s);
                        b = ts4_crc32_cstr_seed_88608590(0, s.first);
                        ts4_reltbl_push_pair_88801A00(svc, &a, &b);
                        ts4_destroy_owned_object(s.first);
                    }
                }
            }
            pack->vt->destroy(pack, 1);
        }
        ts4_ref_holder_dtor_8841DBA0(&holder);
    }
    ts4_destroy_owned_object(path.first);
}
