/* 0x888DA288: device-select deferred action: clear the "device chosen" byte lbl_88C46F6A, then queue
 * ts4_set_u8_lbl_88C46F6A_888BFCE0 on service 0x11A98C5A with key 0x83DE4BDF (mode 2), passing arg.
 * Levers: AF (service id and key as one-word structs by value) fixes the argument set-up around the
 * find_service call (12 off -> 3), and a volatile flag byte (it is polled from the UI side) puts the
 * lis/li pair of the clear in the original's registers. Former draft: src/xbox360/drafts/pr2_signin_near.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8DsId { u32 value; } Q5sNmo8DsId;
extern volatile u8 lbl_88C46F6A;
extern void *ts4_find_service(Q5sNmo8DsId id);
extern void ts4_set_u8_lbl_88C46F6A_888BFCE0(void);
extern void fn_886260B8(void *svc, Q5sNmo8DsId key, int arg, u32 a, u32 b, void (*cb)(void *), u32 c, u32 d);

static Q5sNmo8DsId q5s_ds_id(u32 v)
{
    Q5sNmo8DsId s;
    s.value = v;
    return s;
}

void ts4_device_select_deferred_888DA288(int arg)
{
    void *svc;
    lbl_88C46F6A = 0;
    svc = ts4_find_service(q5s_ds_id(0x11A98C5Au));
    fn_886260B8(svc, q5s_ds_id(0x83DE4BDFu), arg, 0, 2, (void (*)(void *))ts4_set_u8_lbl_88C46F6A_888BFCE0, 0, 0);
}
