/* 0x881C68D0: resize of the 0x38-element array embedded at +0x380. */
typedef unsigned int u32;
typedef struct Q5f1jSb38Owner {
    char pad000[0x380];
    char *data; /* 0x380 */
    u32 size;   /* 0x384 */
    u32 cap;    /* 0x388 */
} Q5f1jSb38Owner;
extern void ts4_each_call_881C2390(char *elems, u32 count);
extern void ts4_sb38_grow_881C6998(Q5f1jSb38Owner *s, u32 n);
extern void ts4_xvariant_construct_n_881C6A30(char *p, u32 n);

void ts4_sb38_resize_881C68D0(Q5f1jSb38Owner *self, u32 n)
{
    if (n == 0) {
        ts4_each_call_881C2390(self->data, self->size);
        self->size = 0;
        return;
    }
    if (n <= self->cap) {
        if (self->size < n) {
            ts4_xvariant_construct_n_881C6A30(self->data + self->size * 0x38, n - self->size);
        } else if (self->size > n) {
            ts4_each_call_881C2390(self->data + n * 0x38, self->size - n);
        }
    } else {
        ts4_sb38_grow_881C6998(self, n);
        ts4_xvariant_construct_n_881C6A30(self->data + self->size * 0x38, n - self->size);
    }
    self->size = n;
}
