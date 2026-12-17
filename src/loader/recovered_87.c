typedef struct {
    char reserved[22308];
    int width;
    unsigned int scaled_width[3];
    int height;
    unsigned int scaled_height[3];
} Dimensions;

void fn_832D9408(Dimensions *d, int width, int height)
{
    d->height = height;
    d->width = width;
    d->scaled_width[0] = (15 - (int)(width * -0.75)) & ~15u;
    d->scaled_height[0] = (15 - (int)(height * -0.75)) & ~15u;
    d->scaled_width[1] = (15 - (int)(width * -0.625)) & ~15u;
    d->scaled_height[1] = (15 - (int)(height * -0.625)) & ~15u;
    d->scaled_width[2] = (15 - (int)(width * -0.5)) & ~15u;
    d->scaled_height[2] = (15 - (int)(height * -0.5)) & ~15u;
}
