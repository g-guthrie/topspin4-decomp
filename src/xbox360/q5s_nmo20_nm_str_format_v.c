/* fn_8819C000 @ 0x8819C000 (/Oc, LTCG route).
 * ATL CStringT<char>::FormatV over trio: count via custom stream, GetBuffer, vsnprintf, SetLength.
 */
typedef char *va_list;
typedef struct Q5sNmo20NsStr { char *data; } Q5sNmo20NsStr;
#define Q5S_NMO20_NS_LEN(d) (*(int *)((char *)(d) - 0xC))
typedef struct trio_class_t trio_class_t;
extern char *ts4_string_get_buffer_8819B5F8(Q5sNmo20NsStr *s, int n);
extern int fn_8819F480(void *destination, int destinationSize, void (*OutStream)(trio_class_t *, int),
                       const char *format, va_list *arglist);
extern void ts4_if_get_u32_off8_8819F528(trio_class_t *self, int output);
extern int ts4_get_u32_off0_8819AFB0(void *closure, int c);
extern int lib4_trio_vsnprintf_8819C9A8(char *buffer, unsigned int max, const char *format, va_list args);
typedef struct Q5sNmo20NsCustom { int (*stream)(void *, int); void *closure; } Q5sNmo20NsCustom;
static __inline int q5s_nmo20_ns_vcprintf(int (*stream)(void *, int), void *closure, const char *format, va_list args)
{
    Q5sNmo20NsCustom data;
    data.stream = stream;
    data.closure = closure;
    return fn_8819F480(&data, 0, ts4_if_get_u32_off8_8819F528, format, &args);
}
static __inline void q5s_nmo20_ns_setlen(Q5sNmo20NsStr *s, int n)
{
    Q5S_NMO20_NS_LEN(s->data) = n;
    s->data[n] = 0;
}
void fn_8819C000(Q5sNmo20NsStr *s, const char *format, va_list args)
{
    int n = 0;
    q5s_nmo20_ns_vcprintf(ts4_get_u32_off0_8819AFB0, &n, format, args);
    {
        int len = n;
        char *d = ts4_string_get_buffer_8819B5F8(s, len);
        lib4_trio_vsnprintf_8819C9A8(d, len + 1, format, args);
        q5s_nmo20_ns_setlen(s, len);
    }
}
