/* Swing_DLL.xex 0x88888210 (input): start the storage-device selector for a save of `bytes` bytes.
 * Clears the overlapped block (+0x24), computes the content size, and unless `any_device` is set keeps the
 * current device (+0x20) when it still has room. Otherwise resets the selector, remembers the previous
 * device (+0x254), shows the device-selector UI (flag 0x200 unless `no_ui`; always when the device is unusable) and records the pending
 * request (+0x260/+0x268/+0x270) unless the call failed at once. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct Q5f2jDsOverlapped { u32 w[7]; } Q5f2jDsOverlapped;
typedef struct Q5f2jDsDeviceData { u32 id; u32 type; u64 total; u64 free; u16 name[27]; } Q5f2jDsDeviceData;
typedef struct Q5f2jDsPadRec { char pad[0x10]; int id; } Q5f2jDsPadRec;
typedef struct Q5f2jDsEngine { char pad[0x234]; void *modules; } Q5f2jDsEngine;
typedef struct Q5f2jDsSel {
    char p0[0x1c];
    u32 pad_index;
    u32 device_id;
    Q5f2jDsOverlapped ov;
    char p40[0xc];
    u8 f4c;
    char p4d[0x207];
    u32 prev_device;
    char p258[4];
    u8 f25c; u8 f25d; u8 f25e; u8 f25f;
    u8 pending;
    char p261[7];
    u64 pending_bytes;
    u32 pending_flags;
} Q5f2jDsSel;
extern Q5f2jDsEngine *lbl_88D45B1C;
extern u64 fn_8857B308(u64 bytes, u32 b);
extern u32 ts4_tailcall_XamContentGetDeviceData_8857B300(u32 device, Q5f2jDsDeviceData *out);
extern u32 ts4_tailcall_XamShowDeviceSelectorUI_8857A6C8(int user, u32 content_type, u32 flags, u64 bytes,
                                                           u32 *device_id, Q5f2jDsOverlapped *ov);
extern void ts4_device_selector_reset_88887A00(Q5f2jDsSel *s);
extern Q5f2jDsPadRec *ts4_pad_record_find_88614938(void *modules, u32 pad_index);
void fn_88888210(Q5f2jDsSel *s, u32 bytes, u8 a, u8 any_device, u8 no_ui);

void fn_88888210(Q5f2jDsSel *s, u32 bytes, u8 a, u8 any_device, u8 no_ui)
{
    Q5f2jDsDeviceData d;
    Q5f2jDsOverlapped *ov = &s->ov;
    Q5f2jDsPadRec *rec;
    u64 need;
    u32 flags;
    u32 *p = ov->w;
    int i;
    for (i = 0; i < 7; i++)
        *p++ = 0;
    need = fn_8857B308(bytes, 0);
    flags = no_ui ? 0 : 0x200;
    if (!any_device && s->device_id) {
        if (ts4_tailcall_XamContentGetDeviceData_8857B300(s->device_id, &d) == 0 && need <= d.free)
            return;
        flags = 0x200;
    }
    ts4_device_selector_reset_88887A00(s);
    s->prev_device = s->device_id;
    rec = ts4_pad_record_find_88614938(lbl_88D45B1C->modules, s->pad_index);
    ts4_tailcall_XamShowDeviceSelectorUI_8857A6C8(rec ? rec->id : -1, 1, flags, need, &s->device_id, ov);
    if (ov->w[0] != 0x3e5) {
        s->pending_bytes = need;
        s->pending_flags = flags;
        s->pending = 1;
    }
    s->f25c = a;
    s->f4c = 1;
    s->f25f = 0;
}
