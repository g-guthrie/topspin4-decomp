/* q5f1m_eng: 0x8863A7F0 (LTCG route, /Oc; contexts flags(/Ob1):q5s_eng_crc.c, q5s_eng_format_text.c, pool primer).
 * The hash compare is written once per component type: the three copies are tail-merged by the compiler, but
 * their use count is what puts the hash in a volatile register (r6) ahead of the count and the type constants.
 * A single compare after the if/else chain gives the same code with the registers rotated (14 off). */
/* eng r10: 0x8863A7F0 finds the component of a host whose name hash equals the hash of
   "Crc<crc32(name)>" (three component types keep the hash at different offsets). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sEngCfRef { int off; u32 type; } Q5sEngCfRef;
typedef struct Q5sEngCfTable { int table_off; u32 count; } Q5sEngCfTable;
typedef struct Q5sEngCfOwner { u8 pad[0x488]; Q5sEngCfTable *table; } Q5sEngCfOwner;

extern char lbl_880F60E8[];   /* "Crc%X" */
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);

#ifdef _MSC_VER
#define Q5S_ENG_CF_INLINE static __forceinline
#else
#define Q5S_ENG_CF_INLINE static inline
#endif

Q5S_ENG_CF_INLINE void *q5s_eng_cf_find(Q5sEngCfTable *t, u32 hash)
{
    void *found = 0;
    u32 i, n;
    if ((long)t != 0) {
        n = t->count;
        for (i = 0; n > i; i++) {
            Q5sEngCfRef *r = (Q5sEngCfRef *)((char *)t + (i * 8 + t->table_off));
            char *obj;
            if (r->type == 0x142F399B) {
                obj = (char *)r + r->off;
                if (*(u32 *)(obj + 0xc0) == hash) { found = obj; break; }
            } else if (r->type == 0x3F176F9D) {
                obj = (char *)r + r->off;
                if (*(u32 *)(obj + 0x5c) == hash) { found = obj; break; }
            } else if (r->type == 0xED7E778D) {
                obj = (char *)r + r->off;
                if (*(u32 *)(obj + 0x188) == hash) { found = obj; break; }
            }
        }
    }
    return found;
}

void *ts4_comp_find_by_crc_name_8863A7F0(Q5sEngCfOwner *self, const char *name)
{
    char buf[0x400];
    ts4_format_text(buf, 0x400, lbl_880F60E8, ts4_crc32_cstr_seed_88608590(0, name));
    return q5s_eng_cf_find(self->table, ts4_crc32_cstr_seed_88608590(0, buf));
}
