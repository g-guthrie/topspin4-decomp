typedef struct { float r, g, b, a; } Pixel;
typedef struct {
    char pad[0x24];
    Pixel key;
    char reserved[0x68-0x34];
    unsigned int width;
} Row;

void fn_882D2220(Row *row, Pixel *p)
{
    Pixel *end = p + row->width;
    for (; p < end; ++p) {
        if (p->r == row->key.r && p->g == row->key.g &&
            p->b == row->key.b && p->a == row->key.a)
            p->r = p->g = p->b = p->a = 0.0f;
    }
}
