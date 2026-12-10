/* q5f1n_eng: 0x8863B6E8. When the owner's name string at +0x464 is in use and holds a "[...]" part, copies the
 * bracketed text, builds a unique name from it (suffix: the owner's own text at +0x470 when the byte at +0x498 is
 * set, else the caller's) and returns the component found under that name. Returns 0 otherwise. */
typedef unsigned char u8;
typedef unsigned int u32;

#ifdef _MSC_VER
void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

typedef struct Q5f1nBnString { char *chars; } Q5f1nBnString;
typedef struct Q5f1nBnOwner {
    u8 pad000[0x464];
    Q5f1nBnString name; /* +0x464 */
    u8 pad468[8];
    const char *own_suffix; /* +0x470 */
    u8 pad474[0x14];
    int name_set; /* +0x488 */
    u8 pad48c[0xc];
    u8 use_own_suffix; /* +0x498 */
} Q5f1nBnOwner;

int ts4_string_rfind_char_88162BB8(const Q5f1nBnString *s, char c);
int ts4_unique_name_8863B3E8(Q5f1nBnOwner *self, const char *prefix, const char *suffix, char *out);
void *ts4_comp_find_by_crc_name_8863A7F0(Q5f1nBnOwner *self, const char *name);

void *fn_8863B6E8(Q5f1nBnOwner *self, const char *suffix)
{
    char prefix[0x100];
    char name[0x100];
    void *result = 0;
    if (self->name_set != 0) {
        int open = ts4_string_rfind_char_88162BB8(&self->name, '[');
        int close = ts4_string_rfind_char_88162BB8(&self->name, ']');
        if (open != -1 && close != -1) {
            int n = close - open - 1;
            memcpy(prefix, self->name.chars + open + 1, n);
            prefix[n] = 0;
            if ((u8)ts4_unique_name_8863B3E8(self, prefix, self->use_own_suffix ? self->own_suffix : suffix, name))
                result = ts4_comp_find_by_crc_name_8863A7F0(self, name);
        }
    }
    return result;
}
