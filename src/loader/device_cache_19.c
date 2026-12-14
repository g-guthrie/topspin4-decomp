/* Rebuild the cached 0x600-byte device state when its contents change. */
#ifndef _MSC_VER /* host syntax check only (tests/test_symbol_map.py) */
#define memcmp ts4_host_memcmp
#define memcpy ts4_host_memcpy
#endif
int memcmp(const void *a, const void *b, unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);
#ifdef _MSC_VER
#pragma intrinsic(memcmp)
#endif
typedef struct DeviceState {
    char pad[0x3B70];
    unsigned char blob[0x600];
    char p2[0x421C - 0x4170];
    unsigned int flags;
    char p3[0x5E6C - 0x4220];
    void *dev;
    unsigned int st;
} DeviceState;
void fn_830D2FA8(unsigned char *, int, int);
void fn_830D2EC0(unsigned char *buf, int a, int b);
int ts4l_import_KeGetCurrentProcessType_835173B8(void);
int fn_8340C4F8(void *dev, unsigned char *blob, int n);
void fn_830B44F0(DeviceState *t, int a)
{
    unsigned char buf[0x600];
    fn_830D2EC0(buf, a, 0);
    if (memcmp(buf, t->blob, 0x600) != 0) {
        if (ts4l_import_KeGetCurrentProcessType_835173B8() != 2) {
            if (t->dev && !(t->st & 0x80000000))
                fn_8340C4F8(t->dev, t->blob, 0x600);
            t->st |= 0x80000000;
        }
        memcpy(t->blob, buf, 0x600);
        t->flags |= 2;
    }
}

void fn_830B45D8(DeviceState *t, int a)
{
    unsigned char buf[0x600];
    fn_830D2FA8(buf, a, 0);
    if (memcmp(buf, t->blob, 0x600) != 0) {
        if (ts4l_import_KeGetCurrentProcessType_835173B8() != 2) {
            if (t->dev && !(t->st & 0x80000000))
                fn_8340C4F8(t->dev, t->blob, 0x600);
            t->st |= 0x80000000;
        }
        memcpy(t->blob, buf, 0x600);
        t->flags |= 2;
    }
}
