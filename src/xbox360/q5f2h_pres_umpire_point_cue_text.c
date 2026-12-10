/* Swing_DLL.xex 0x8888D700: umpire cue text for the point record at rally+0x110. Three fixed formats
 * (flag +0x54 with kind +0x58 in {0x007925F4, 0x70D81E2F}; flag with kind 0x4FA695A1; kind2 +0x64 ==
 * 0x990377A5); otherwise a word chosen from the float +0x68 (two threshold ladders selected by the byte
 * rally+0x95) is put in a string and formatted with one of three formats chosen by kind2.
 * Route: LTCG /Oc.
 * Codegen note: the word ladder is one inline with early returns and ONE shared default return. Two
 * complete if/else chains (or ternaries, or one helper per ladder) let the compiler merge the last
 * compare of both ladders (`lfs; b` into a shared fcmpu, 0x10 bytes short). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2hUpName { const char *p; char buf[0x10c]; } Q5f2hUpName;
typedef struct Q5f2hUpInfo { char p0[0x54]; u8 b54; char p55[3]; u32 k58; char p5c[8]; u32 k64; float f68; } Q5f2hUpInfo;
typedef struct Q5f2hUpRally { char pad0[0x95]; u8 b95; char p96[0x7a]; Q5f2hUpInfo info; } Q5f2hUpRally;
typedef struct Q5f2hUpEvents { char pad0[0x30]; Q5f2hUpRally *rally; } Q5f2hUpEvents;
extern const char lbl_880DE544[], lbl_880DE558[], lbl_880DE570[], lbl_880C1320[], lbl_880DE584[], lbl_880DE598[], lbl_880DE5A4[], lbl_880DE58C[], lbl_880DE5E0[], lbl_880DE5C4[], lbl_880DE5AC[];
extern const float lbl_880D0938;
extern int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern void ts4_small_string256_from_cstr_881A5020(Q5f2hUpName *out, const char *s);
extern void ts4_byte_string_assign_8816D090(Q5f2hUpName *self, const Q5f2hUpName *other);

Q5f2hUpName *ts4_umpire_point_cue_text_8888D700(Q5f2hUpName *out, const Q5f2hUpEvents *ev);
static __forceinline const char *q5f2h_up_word(u8 b95, float v)
{
    if (b95) {
        if (v < 0.4f) return lbl_880C1320;
        if (v < lbl_880D0938) return lbl_880DE584;
    } else {
        if (v < 0.2f) return lbl_880DE598;
        if (v < 0.4f) return lbl_880DE5A4;
        if (v < 0.6f) return lbl_880C1320;
        if (v < 0.8f) return lbl_880DE584;
    }
    return lbl_880DE58C;
}

Q5f2hUpName *ts4_umpire_point_cue_text_8888D700(Q5f2hUpName *out, const Q5f2hUpEvents *ev)
{
    char text[64];
    Q5f2hUpName s0, s1;
    Q5f2hUpRally *rally = ev->rally;
    Q5f2hUpInfo *info = &rally->info;
    if (info->b54 && (info->k58 == 0x7925F4 || info->k58 == 0x70D81E2F)) {
        ts4_format_text(text, sizeof(text), lbl_880DE544);
    } else if (info->b54 && info->k58 == 0x4FA695A1) {
        ts4_format_text(text, sizeof(text), lbl_880DE558);
    } else if (info->k64 == 0x990377A5) {
        ts4_format_text(text, sizeof(text), lbl_880DE570);
    } else {
        float v = info->f68;
        const char *w;
        const char *fmt;
        ts4_small_string256_from_cstr_881A5020(&s0, lbl_880C1320);
        w = q5f2h_up_word(rally->b95, v);
        ts4_small_string256_from_cstr_881A5020(&s1, w);
        ts4_byte_string_assign_8816D090(&s0, &s1);
        if (info->k64 == 0xF578057A || info->k64 == 0x7EB30F90) fmt = lbl_880DE5AC;
        else if (info->k64 == 0xD9FA1B37 || info->k64 == 0xC718DAAA) fmt = lbl_880DE5C4;
        else fmt = lbl_880DE5E0;
        ts4_format_text(text, sizeof(text), fmt, s0.p);
    }
    ts4_small_string256_from_cstr_881A5020(out, text);
    return out;
}
