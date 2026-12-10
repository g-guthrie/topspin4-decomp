/* Swing_DLL.xex 0x888E70F0: pick the display's view count from the publisher mode. With a display present,
 * resolve the named record (handle from lbl_880D85CC, type hash 0xF895ECB1); mode 0x1DCA7285 gives 2 views
 * when the record's kind (+0x22c) is 0xCD0B222F and 4 otherwise, any other mode gives 1.
 * Codegen note: the display global is read into a local after the resolve call, and the three calls stay
 * separate statements (a merged `n` local or an early `!=` test changes the block layout). */
typedef unsigned int u32;
typedef struct Q5f2fTriple { u32 a, b, c; } Q5f2fTriple;
typedef struct Q5f2fRec { char pad[0x22c]; u32 kind; } Q5f2fRec;
typedef struct Q5f2fPublisher { char pad[0x18]; u32 mode; } Q5f2fPublisher;
typedef struct Q5f2fDisplay { char pad[0x10]; char views[4]; } Q5f2fDisplay;
extern Q5f2fDisplay *lbl_88D45AD4;
extern const char lbl_880D85CC[];
extern void ts4_if_set_u32_off0_8862C0E8(Q5f2fTriple *out, const char *name);
extern Q5f2fRec *ts4_glue_handle_resolve_88923530(u32 id, Q5f2fTriple h, u32 hash);
extern void ts4_set_view_count_886ECAE0(void *views, int n);

void ts4_pub_update_view_count_888E70F0(Q5f2fPublisher *self);

void ts4_pub_update_view_count_888E70F0(Q5f2fPublisher *self)
{
    if (lbl_88D45AD4 != 0) {
        Q5f2fTriple h;
        Q5f2fRec *r;
        Q5f2fDisplay *d;
        ts4_if_set_u32_off0_8862C0E8(&h, lbl_880D85CC);
        r = ts4_glue_handle_resolve_88923530(h.c, h, 0xF895ECB1);
        d = lbl_88D45AD4;
        if (self->mode == 0x1DCA7285) {
            if (r->kind == 0xCD0B222F)
                ts4_set_view_count_886ECAE0(d->views, 2);
            else
                ts4_set_view_count_886ECAE0(d->views, 4);
        } else {
            ts4_set_view_count_886ECAE0(d->views, 1);
        }
    }
}
