/* Swing_DLL.xex 0x887F2000 (0xd0, LTCG /Oc): select an entry: notify slot 0x18 for the new id (flag 1), then either
 * notify the current entry (ts4_kt_top_887F1F00) with flag 0 or, when there is none, pass the 0x7C161A2B key entry to slot 0x34.
 * Check: fn_check_ltcg.py <this> ts4_kt_select_887F2000=0x887F2000 --flags /Oc */
typedef unsigned int u32;
typedef struct Q5sNmo33KtArg { char pad[0x10]; int id; } Q5sNmo33KtArg;
typedef struct Q5sNmo33KtVt {
    void *s[6];
    void (*s18)(void *, int, int, int, int);
    void *s1c[6];
    void (*s34)(void *, void *);
} Q5sNmo33KtVt;
typedef struct Q5sNmo33KtObj { Q5sNmo33KtVt *vt; } Q5sNmo33KtObj;
extern Q5sNmo33KtArg *ts4_kt_top_887F1F00(Q5sNmo33KtObj *);
extern void *fn_887F0CA0(void *, const u32 *);
void ts4_kt_select_887F2000(Q5sNmo33KtObj *self, Q5sNmo33KtArg *a)
{
    Q5sNmo33KtArg *cur;
    if (!a || a->id == -1)
        return;
    self->vt->s18(self, a->id, 1, 0, 0);
    cur = ts4_kt_top_887F1F00(self);
    if (cur && cur->id != -1) {
        self->vt->s18(self, cur->id, 0, 0, 0);
    } else {
        Q5sNmo33KtVt *vt = self->vt;
        u32 key = 0x7C161A2Bu;
        vt->s34(self, fn_887F0CA0(self, &key));
    }
}
