/* Q5S pub: worker thread loop. LTCG route (/Oc). */
typedef struct Q5sPubThreadOwner { char pad0000[0x2a88]; unsigned int handle; } Q5sPubThreadOwner;
typedef struct Q5sPubRenderState { char pad00000[0x1562c]; unsigned int pending; char pad15630[0x19]; unsigned char busy; } Q5sPubRenderState;

extern unsigned int fn_8857C8C8(void); /* current thread id (KPCR thread +0x14c) */
extern void fn_8873B890(Q5sPubRenderState *s);
extern void fn_8875EB68(Q5sPubRenderState *s);
extern Q5sPubRenderState *lbl_88D45AD4;

/* Swing_DLL.xex 0x889055A0: thread entry; refresh the owner's handle, then forever run the render step and clear
 * the pending/busy flags of the global render state. */
void ts4_pub_thread_main_889055A0(Q5sPubThreadOwner *o)
{
    if (o->handle)
        fn_8857C8C8();
    o->handle = fn_8857C8C8();
    for (;;) {
        Q5sPubRenderState *s;
        fn_8873B890(lbl_88D45AD4);
        s = lbl_88D45AD4;
        s->busy = 0;
        s->pending = 0;
        fn_8875EB68(s);
    }
}
