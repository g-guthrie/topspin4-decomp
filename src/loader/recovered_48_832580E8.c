extern void *fn_833E3AD0(void *, const void *, unsigned int);

void *fn_832580E8(char *d, char *s, int n)
{
    int m = (n / 2) * 4;
    return fn_833E3AD0(d - m, s + m, m);
}
