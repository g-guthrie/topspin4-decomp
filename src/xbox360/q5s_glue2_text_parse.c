/* q5s_glue2_text_parse.c - small text parsers (Top Spin 4, Xbox 360).
 * 0x88864D78: parse the 8 hex chars at +0x16 into an id (0xFFFFFFFF on a bad digit).
 * 0x88864E48: copy the wide-string prefix up to the second space into out.
 * Verified: fn_check_ltcg MATCH, MSVC 16.00.10224 /Oc LTCG, pool primer context. */
#ifdef _MSC_VER
typedef unsigned int ts4_glue_size_t;
typedef unsigned __int64 ts4_glue_u64;
#else
#define __forceinline inline
typedef __SIZE_TYPE__ ts4_glue_size_t;
typedef unsigned long long ts4_glue_u64;
#endif
void *memcpy(void *dst, const void *src, ts4_glue_size_t n);
void *ts4_memset(void *dst, int c, unsigned int n);
char *ts4_copy_bytes(char *dst, const char *src, unsigned int n); /* strncpy */
int ts4_if_fn_88567730(int c); /* tolower */
typedef struct TS4GlueHexId { char pad[0x16]; char hex[8]; } TS4GlueHexId;
static __forceinline ts4_glue_u64 ts4_glue_parse_hex(const char *p)
{
    ts4_glue_u64 v = 0;
    while (*p) {
        ts4_glue_u64 hi = v << 4;
        char c = (char)ts4_if_fn_88567730(*p++);
        char d;
        if (c >= '0' && c <= '9')
            d = (char)(c - '0');
        else if (c >= 'a' && c <= 'f')
            d = (char)(c - 'a' + 10);
        else
            return 0xFFFFFFFFu;
        v = hi | d;
    }
    return v;
}
unsigned int ts4_glue_parse_hex_id_88864D78(TS4GlueHexId *self)
{
    char buf[9];
    ts4_memset(buf, 0, 9);
    ts4_copy_bytes(buf, self->hex, 8);
    return (unsigned int)ts4_glue_parse_hex(buf);
}

static __forceinline const unsigned short *ts4_glue_wcschr(const unsigned short *s, unsigned short c)
{
    for (; *s; ++s)
        if (*s == c)
            return s;
    return 0;
}
void ts4_glue_copy_two_words_88864E48(const unsigned short *s, unsigned short *out)
{
    const unsigned short *p = ts4_glue_wcschr(s, ' ');
    int n = 0;
    if (p) {
        p = ts4_glue_wcschr(p + 1, ' ');
        if (p) {
            n = (int)(p - s);
            memcpy(out, s, n * 2);
        }
    }
    out[n] = 0;
}
