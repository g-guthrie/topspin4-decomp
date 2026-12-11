/* Swing_DLL.xex 0x88908958: one-shot percentage readout. When the owner is not busy (+0x1f) and the record
 * has not been shown yet (+0x60), mark it shown, take a = 100 - floor(*left * 100) and b = floor(*right * 100),
 * remember a at +0x6c and format them into the record's object (889073D8) with the message id at +0x14 when
 * the owner's alt flag (+0x22) is set, else the one at +0x10.
 * Route: LTCG /Oc (100.0f comes from the module pool). Codegen note: the +0x6c store is written after the
 * second floor() statement; written between the two it is emitted before the second multiply. */
typedef unsigned int u32;
typedef unsigned char u8;
extern double floor(double);
typedef struct Q5f2fPctOwner { char pad[0x1f]; u8 busy; char pad20[2]; u8 alt; } Q5f2fPctOwner;
typedef struct Q5f2fPctRec { char pad[0x10]; u32 id_a; u32 id_b; char pad18[0x48]; u8 done; char pad61[3]; float *left; float *right; int percent; char pad70[4]; void *obj; } Q5f2fPctRec;
extern void fn_889073D8(Q5f2fPctOwner *self, void *obj, u32 a, u32 b, u32 c);

void ts4_pub_show_percent_once_88908958(Q5f2fPctOwner *self, Q5f2fPctRec *r);

void ts4_pub_show_percent_once_88908958(Q5f2fPctOwner *self, Q5f2fPctRec *r)
{
    if (!self->busy && !r->done) {
        int a, b;
        r->done = 1;
        a = 100 - (int)(float)floor(*r->left * 100.0f);
        b = (int)(float)floor(*r->right * 100.0f);
        r->percent = a;
        fn_889073D8(self, r->obj, self->alt ? r->id_b : r->id_a, a, b);
    }
}
