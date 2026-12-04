/* nmo31: 0x887BFCF0. If the owner record vector at +0xB8 (0x40-byte records) is not empty, it passes every 12-byte item of each record inner vector (+0x30) by value to fn_8877CA50(lbl_88D45A60->mgr, item, rec), then clears the vector. The forms that match: empty/begin/end helpers that take &s->recs at each call (begin is a real reload, end is a clrrwi copy), and inner size/at helpers that take &it->items (end is loaded before begin, begin reloads every iteration). LTCG route, no context. */
typedef unsigned int u32;
typedef struct Q5sNmo31FkItem { u32 a, b, v; } Q5sNmo31FkItem;
typedef struct Q5sNmo31FkIv { Q5sNmo31FkItem *b, *e, *c; } Q5sNmo31FkIv;
typedef struct Q5sNmo31FkRec { char pad[0x30]; Q5sNmo31FkIv items; char pad2[0x40 - 0x3c]; } Q5sNmo31FkRec;
typedef struct Q5sNmo31FkVec { Q5sNmo31FkRec *b, *e, *c; } Q5sNmo31FkVec;
typedef struct Q5sNmo31FkOwner { char pad[0xb8]; Q5sNmo31FkVec recs; } Q5sNmo31FkOwner;
typedef struct Q5sNmo31FkGlob { char pad[0x31c]; void *mgr; } Q5sNmo31FkGlob;
extern Q5sNmo31FkGlob *lbl_88D45A60;
extern void fn_8877CA50(void *mgr, Q5sNmo31FkItem k, Q5sNmo31FkRec *r);
extern void ts4_vec40_clear_88213C08(Q5sNmo31FkVec *v);

static Q5sNmo31FkRec *q5s_nmo31_fk_begin(Q5sNmo31FkVec *v) { return v->b; }
static Q5sNmo31FkRec *q5s_nmo31_fk_end(Q5sNmo31FkVec *v) { return v->e; }
static int q5s_nmo31_fk_empty(Q5sNmo31FkVec *v) { return v->b == v->e; }
static u32 q5s_nmo31_fk_n(Q5sNmo31FkIv *v) { return v->e - v->b; }
static Q5sNmo31FkItem *q5s_nmo31_fk_at(Q5sNmo31FkIv *v, u32 i) { return &v->b[i]; }

void ts4_rec_items_flush_887BFCF0(Q5sNmo31FkOwner *s)
{
    if (!q5s_nmo31_fk_empty(&s->recs)) {
        Q5sNmo31FkRec *it = q5s_nmo31_fk_begin(&s->recs);
        Q5sNmo31FkRec *end = q5s_nmo31_fk_end(&s->recs);
        for (; it != end; ++it) {
            u32 i;
            for (i = 0; i < q5s_nmo31_fk_n(&it->items); i++)
                fn_8877CA50(lbl_88D45A60->mgr, *q5s_nmo31_fk_at(&it->items, i), it);
        }
        ts4_vec40_clear_88213C08(&s->recs);
    }
}
