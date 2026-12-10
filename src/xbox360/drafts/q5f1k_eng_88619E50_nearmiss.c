/* nearmiss: 13 off (perm best 13); pure scheduling: data addi vs strlen mr, tmp[n]=0 stbx placement, add operand order; plain and LTCG agree. Sister 0x8861A008 shares the body. */
/* Q5 F1k: Swing_DLL.xex 0x88619E50 (eng): pack the entries of one directory into a flat listing.
 * Under the registry lock (+0x2DD0): normalises dir, hashes it, and for every registered file whose directory
 * hash (+0x204) matches writes a record to out: the file name with the prefix length stripped (at most 0x3B
 * characters), the words +0x200 / +0x204, the blob's word +8, its size (blob vslot 5) and then the blob bytes
 * (blob +0x1C). Records are packed back to back. */
#ifdef _MSC_VER
extern unsigned int strlen(const char *);
extern void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1kBlob Q5f1kBlob;
typedef struct Q5f1kBlobVt { void *s[5]; u32 (*size)(Q5f1kBlob *self); } Q5f1kBlobVt;
struct Q5f1kBlob { const Q5f1kBlobVt *vt; u32 w4; u32 w8; u8 padc[0x10]; const void *data; };
typedef struct Q5f1kFile { char name[0x200]; u32 w200; u32 dir_hash; Q5f1kBlob *blob; } Q5f1kFile;
typedef struct Q5f1kLock Q5f1kLock;
typedef struct Q5f1kLockVt { void *s0; void (*lock)(Q5f1kLock *self); void (*unlock)(Q5f1kLock *self); } Q5f1kLockVt;
struct Q5f1kLock { const Q5f1kLockVt *vt; };
typedef struct Q5f1kRegistry {
    u8 pad0[0x24];
    Q5f1kFile **first;      /* +0x24 */
    Q5f1kFile **last;       /* +0x28 */
    u8 pad2c[0x2dd0 - 0x2c];
    Q5f1kLock lock;         /* +0x2DD0 */
} Q5f1kRegistry;
typedef struct Q5f1kPacked {
    char name[0x3c];
    u32 w3c;
    u32 dir_hash;
    u32 w44;
    u32 size;
    u8 data[1];             /* +0x4C */
} Q5f1kPacked;
void ts4_normalize_dir_path_88606978(char *out, const char *in);
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);

void ts4_dir_list_pack_88619E50(Q5f1kRegistry *self, const char *dir, Q5f1kPacked *out, const char *prefix)
{
    char path[0x200];
    char tmp[0x40];
    u32 hash;
    Q5f1kFile **it;
    Q5f1kFile **last;
    self->lock.vt->lock(&self->lock);
    ts4_normalize_dir_path_88606978(path, dir);
    hash = ts4_crc32_cstr_seed_88608590(0, path);
    last = self->last;
    for (it = self->first; it != last; it++) {
        Q5f1kFile *f = *it;
        if (hash == f->dir_hash) {
            u8 *data = out->data;
            u32 name_len = strlen(f->name);
            u32 prefix_len = strlen(prefix);
            const char *src = f->name + strlen(prefix);
            u32 n = name_len - prefix_len;
            memcpy(tmp, src, n);
            tmp[n] = 0;
            out->w3c = f->w200;
            out->dir_hash = (*it)->dir_hash;
            out->size = (*it)->blob->vt->size((*it)->blob);
            out->w44 = (*it)->blob->w8;
            {
                char *d = out->name;
                char *e = out->name + 0x3b;
                const char *s = tmp;
                while (d != e && *s) *d++ = *s++;
                *d = 0;
            }
            memcpy(data, (*it)->blob->data, out->size);
            out = (Q5f1kPacked *)(data + out->size);
        }
    }
    self->lock.vt->unlock(&self->lock);
}
