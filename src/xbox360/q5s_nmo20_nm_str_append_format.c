/* ts4_str_append_format_8819BF38 @ 0x8819BF38 (/Oc, LTCG route).
 * ATL CStringT<char>::AppendFormat(fmt, ...): va_start, then AppendFormatV force-inlined
 * (count via trio custom stream, GetBuffer(len+n), vsnprintf at d+len, SetLength).
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
#ifdef _MSC_VER
typedef char *va_list;
void __cdecl __va_start(va_list *ap, ...);
#define va_start(ap, v) (__va_start(&(ap), (v)))
#define va_end(ap) ((ap) = (va_list)0)
#else
typedef char *va_list;
#define va_start(ap, v) ((ap) = (va_list)&(v))
#define va_end(ap) ((ap) = (va_list)0)
#endif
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
    { char *d; char **pd = &d; *pd = s->data; d[n] = 0; }
}
static __forceinline void q5s_nmo20_ns_append_format_v(Q5sNmo20NsStr *s, const char *format, va_list args)
{
    int len = Q5S_NMO20_NS_LEN(s->data);
    int n = 0;
    q5s_nmo20_ns_vcprintf(ts4_get_u32_off0_8819AFB0, &n, format, args);
    {
        int add = n;
        char *d = ts4_string_get_buffer_8819B5F8(s, len + add);
        lib4_trio_vsnprintf_8819C9A8(d + len, add + 1, format, args);
        q5s_nmo20_ns_setlen(s, len + add);
    }
}
void ts4_str_append_format_8819BF38(Q5sNmo20NsStr *s, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    q5s_nmo20_ns_append_format_v(s, format, args);
    va_end(args);
}
