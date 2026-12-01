/* Input/IO subsystem (q5s round 7): file-system helpers of the IO driver.
 * Byte-matched with tools/fn_check_ltcg.py (LTCG route, /Oc, pp1_pool_primer.c context). */
extern void *ts4_memset(void *p, int v, unsigned int n);
extern char *fn_88563500(const char *s, int c);                 /* strchr-like: first c in s or 0 */
extern void *ts4_copy_bytes(void *dst, const void *src, unsigned int n);
extern int fn_88568C20(const char *path);                       /* create one directory */

/* Swing_DLL.xex 0x88884380 (vtable slot of lbl_880DF260+0x50): copy path (at most 0x1FE chars), turn '/'
 * into '\\', then create every directory prefix ending at a '\\' and finally the whole path. */
void ts4_io_create_path_dirs_88884380(void *self, const char *path)
{
    char buf[0x200];
    char tmp[0x200];
    char *d = buf;
    char *p;
    (void)self;
    do {
        char c = path[d - buf];
        if (!c)
            break;
        *d++ = c;
    } while (d != buf + 0x1fe);
    *d = 0;
    for (p = buf; *p; p++) {
        if (*p == '/')
            *p = '\\';
    }
    p = buf;
    ts4_memset(tmp, 0, 0x200);
    while (*p) {
        char *q = fn_88563500(p, '\\');
        if (!q) {
            fn_88568C20(buf);
            return;
        }
        ts4_copy_bytes(tmp, buf, q - buf);
        p = q + 1;
        fn_88568C20(tmp);
    }
}
