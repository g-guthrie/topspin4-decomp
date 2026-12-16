typedef unsigned int u32;
extern void ts4_tailcall_fn_8340D830_832255F8(void *p);
extern void ts4_tailcall_fn_8340D830_832255E8(void *p);
extern void ts4l_if_call_seq_u32_off38_83225968(void *p);

void *fn_8322F0A8(char *self, u32 flags)
{
    if (flags & 2) {
        char *base = self - 4;
        int n = *(int *)(self - 4);
        char *e = self + n * 60;
        int i;
        for (i = n - 1; i >= 0; --i) {
            e -= 60;
            ts4l_if_call_seq_u32_off38_83225968(e);
        }
        if (flags & 1) {
            ts4_tailcall_fn_8340D830_832255F8(base);
        }
        return base;
    }
    ts4l_if_call_seq_u32_off38_83225968(self);
    if (flags & 1) {
        ts4_tailcall_fn_8340D830_832255E8(self);
    }
    return self;
}
