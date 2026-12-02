/* q5s glue: release the cached player-creator DNA files (Swing_DLL.xex 0x8878BEF0).
 * For slots 1..4 and for the male and the female file, format the path and, when the file service
 * 0x403EAA1C reports it (slot +0x44 returns 1), hand the path to slot +0x3C. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sGlueDf_Text;
struct Q5sGlueDf_Service {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual void release(Q5sGlueDf_Text *path);      /* +0x3C */
    virtual void v40();
    virtual u8 has(const char *path);                /* +0x44 */
};

extern "C" {
Q5sGlueDf_Service *ts4_find_service(u32 hash);
void *ts4_memset(void *d, int c, u32 n);
int ts4_format_text(char *dst, int size, const char *fmt, ...);
void ts4_assign_formatted_text(Q5sGlueDf_Text *dst, const char *src);
void ts4_destroy_owned_object(void *p);
extern const char lbl_880EC43C[]; /* "Media\\PlayerCreator\\Xml\\DNA\\Male\\PlayerCreated%d.bin" */
extern const char lbl_880EC474[]; /* "Media\\PlayerCreator\\Xml\\DNA\\Female\\PlayerCreated%d.bin" */
}

/* Owned byte string {begin, end, capacity end}. */
struct Q5sGlueDf_Text {
    char *begin;
    char *end;
    char *cap;
    Q5sGlueDf_Text(const char *s) { ts4_assign_formatted_text(this, s); }
    ~Q5sGlueDf_Text() { ts4_destroy_owned_object(begin); }
};

/* 0x8878BEF0 */
extern "C" void ts4_glue_release_dna_files_8878BEF0(void)
{
    Q5sGlueDf_Service *svc = ts4_find_service(0x403EAA1C);
    for (int i = 1; i < 5; i++) {
        char path[0x100];
        ts4_memset(path, 0, 0x100);
        ts4_format_text(path, 0x100, lbl_880EC43C, i);
        if (svc->has(path) == 1) {
            Q5sGlueDf_Text t(path);
            svc->release(&t);
        }
        ts4_memset(path, 0, 0x100);
        ts4_format_text(path, 0x100, lbl_880EC474, i);
        if (svc->has(path) == 1) {
            Q5sGlueDf_Text t(path);
            svc->release(&t);
        }
    }
}
