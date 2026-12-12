/* 0x885E9460: returns the current owner token from fn_8857C8C8 zero-extended to 64 bits */
/* Matched on /Oc (agAH).  */
#ifndef _MSC_VER /* host syntax check only (tests/test_symbol_map.py) */
#define __int64 long long
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
#endif
void *fn_8857C8C8(void);
unsigned __int64 fn_885E9460(void)
{
    return (unsigned int)fn_8857C8C8();
}
