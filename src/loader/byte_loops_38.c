/* Loader_DLL.xex. The pair count is signed, while the byte counts are unsigned. */
void fn_83244730(unsigned char *p, int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        unsigned char second = p[1], first = p[0];
        p[0] = second;
        p[1] = first;
        p += 2;
    }
}

void fn_8327F350(volatile unsigned char *p, unsigned count)
{
    unsigned i;
    for (i = 0; i < count; ++i)
        *p++ = 0;
}

void fn_83329A58(volatile unsigned char *p, unsigned count)
{
    unsigned i;
    for (i = 0; i < count; ++i)
        *p++ = 0;
}
