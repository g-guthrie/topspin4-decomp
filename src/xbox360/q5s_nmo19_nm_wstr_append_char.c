/* q5s_nmo19: append one wide char to a ref-counted wide string (length int at data - 0xC):
 * grow via fn_8819C528 (returns the data pointer), store the char, bump the length, re-terminate. */
typedef unsigned short u16;
typedef struct Q5sNmo19WsStr { u16 *data; } Q5sNmo19WsStr;
#define Q5S_NMO19_WS_LEN(d) (*(int *)((char *)(d) - 0xC))
extern u16 *fn_8819C528(Q5sNmo19WsStr *s, int n);
void ts4_wstr_append_char_8819C288(Q5sNmo19WsStr *s, u16 c)
{
    int len = Q5S_NMO19_WS_LEN(s->data);
    int n = len + 1;
    u16 *d = fn_8819C528(s, n);
    d[len] = c;
    Q5S_NMO19_WS_LEN(s->data) = n;
    s->data[n] = 0;
}
