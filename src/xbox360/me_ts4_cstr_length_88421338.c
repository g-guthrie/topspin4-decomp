/* Swing_DLL.xex 0x88421338: int length of a C string (strlen intrinsic).
 * /Oc. Write it as `(int)strlen(s)` with `unsigned int strlen(const char *)` declared: the int conversion gives the trailing clrrwi. */
#ifndef _MSC_VER /* host syntax check only (tests/test_symbol_map.py) */
#define strlen ts4_host_strlen
#endif
unsigned int strlen(const char *s);

int fn_88421338(const char *s)
{
    return (int)strlen(s);
}
