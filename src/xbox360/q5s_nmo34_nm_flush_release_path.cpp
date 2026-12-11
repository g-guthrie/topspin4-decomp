/* Swing_DLL.xex 0x887EDDE8 (0x154, LTCG /Oc): flush every registered item of the global manager lbl_88D45B38 (lock at +0x120 slot 1, items at +0x30 count +0x124, each item slot 0x68, unlock slot 2), then unless the busy byte +0x234 is set, ask the service named by +0x1c4 whether it has the path (slot 0x44) and if so hand it a formatted text copy of the path (slot 0x3c, text destroyed afterwards), then flush all items again. The flush helper must be forceinline (plain inline stays out of line) and reloads the global each time. Same service API as q5s_glue_r11_dna_files.cpp. */
#ifdef _MSC_VER
#define Q5S_NMO34_FR_INLINE static __forceinline
#else
#define Q5S_NMO34_FR_INLINE static inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo34FrText;
struct Q5sNmo34FrService {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual void release(Q5sNmo34FrText *path);      /* +0x3C */
    virtual void v40();
    virtual u8 has(const char *path);                /* +0x44 */
};
struct Q5sNmo34FrLock {
    virtual void v00();
    virtual void lock();                              /* +0x04 */
    virtual void unlock();                            /* +0x08 */
};
struct Q5sNmo34FrItem {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64();
    virtual void flush();                             /* +0x68 */
};
struct Q5sNmo34FrMgr {
    char pad[0x30];
    Q5sNmo34FrItem *items[60];                        /* +0x30 */
    Q5sNmo34FrLock *lock;                             /* +0x120 */
    u32 count;                                        /* +0x124 */
};
extern "C" {
Q5sNmo34FrService *ts4_find_service(u32 id);
void ts4_assign_formatted_text(Q5sNmo34FrText *dst, const char *src);
void ts4_destroy_owned_object(void *p);
extern Q5sNmo34FrMgr *lbl_88D45B38;
}
struct Q5sNmo34FrText {
    char *begin;
    char *end;
    char *cap;
    Q5sNmo34FrText(const char *s) { ts4_assign_formatted_text(this, s); }
    ~Q5sNmo34FrText() { ts4_destroy_owned_object(begin); }
};
struct Q5sNmo34FrSelf {
    char pad[0x1c4];
    u32 service;                                      /* +0x1c4 */
    char pad2[0x234 - 0x1c8];
    u8 busy;                                          /* +0x234 */
};
Q5S_NMO34_FR_INLINE void q5s_nmo34_fr_flush_all(void)
{
    Q5sNmo34FrMgr *m = lbl_88D45B38;
    Q5sNmo34FrLock *l = m->lock;
    l->lock();
    for (u32 i = 0; i < m->count; i++)
        m->items[i]->flush();
    l->unlock();
}
extern "C" void ts4_flush_release_path_887EDDE8(Q5sNmo34FrSelf *self, const char *path)
{
    q5s_nmo34_fr_flush_all();
    if (!self->busy && ts4_find_service(self->service)->has(path)) {
        Q5sNmo34FrText t(path);
        ts4_find_service(self->service)->release(&t);
    }
    q5s_nmo34_fr_flush_all();
}
