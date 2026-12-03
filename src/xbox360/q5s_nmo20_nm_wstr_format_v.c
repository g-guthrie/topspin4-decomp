/* fn_8819C918 @ 0x8819C918 (/Oc, LTCG route).
 * ATL CStringT<wchar_t>::FormatV over trio: count via custom stream, GetBuffer, vsnprintf, SetLength.
 */
typedef unsigned short u16;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
typedef struct Q5sNmo20WsStr { u16 *data; } Q5sNmo20WsStr;
#define Q5S_NMO20_WS_LEN(d) (*(int *)((char *)(d) - 0xC))
extern u16 *fn_8819C528(Q5sNmo20WsStr *s, int n);
static __inline void q5s_nmo20_ws_setlen(Q5sNmo20WsStr *s, int n)
{
    Q5S_NMO20_WS_LEN(s->data) = n;
    { u16 *d; u16 **pd = &d; *pd = s->data; d[n] = 0; }
}
typedef char *va_list;
typedef struct trio_class_t trio_class_t;
extern int lib4_trio_wide_TrioFormat_881A1CE0(void *destination, int destinationSize,
                                              void (*OutStream)(trio_class_t *, int), const u16 *format,
                                              va_list *arglist);
extern void ts4_if_get_u32_off8_8819F528(trio_class_t *self, int output);
extern int ts4_get_u32_off0_8819AFB0(void *closure, int c);
extern int lib4_trio_wide_vsnprintf_8819AF40(u16 *buffer, unsigned int max, const u16 *format, va_list args);
typedef struct Q5sNmo20WsCustom { int (*stream)(void *, int); void *closure; } Q5sNmo20WsCustom;
static __inline int q5s_nmo20_ws_vcprintf(int (*stream)(void *, int), void *closure, const u16 *format, va_list args)
{
    Q5sNmo20WsCustom data;
    data.stream = stream;
    data.closure = closure;
    return lib4_trio_wide_TrioFormat_881A1CE0(&data, 0, ts4_if_get_u32_off8_8819F528, format, &args);
}
void fn_8819C918(Q5sNmo20WsStr *s, const u16 *format, va_list args)
{
    int n = 0;
    q5s_nmo20_ws_vcprintf(ts4_get_u32_off0_8819AFB0, &n, format, args);
    {
        int len = n;
        u16 *d = fn_8819C528(s, len);
        lib4_trio_wide_vsnprintf_8819AF40(d, len + 1, format, args);
        q5s_nmo20_ws_setlen(s, len);
    }
}
