/*
 * pres: crowd end-of-point applause event name (Swing_DLL.xex 0x8888D930).
 */
#ifdef _MSC_VER
extern void *memset(void *dst, int value, unsigned int size);
#else
#include <string.h>
#endif

/* Small string with a 256-byte inline buffer; `text` points at the characters. */
typedef struct Q5sPresCaStr {
    char *text;                   /* +0x00 8888D930 */
    char body[0x10c];
} Q5sPresCaStr;

typedef struct Q5sPresCaState {
    char pad00[0x130];
    int applause_level;           /* +0x130 8888D930 */
} Q5sPresCaState;

typedef struct Q5sPresCaCrowd {
    char pad00[0x38];
    Q5sPresCaState *state;        /* +0x38 8888D930 */
} Q5sPresCaCrowd;

extern Q5sPresCaStr *ts4_small_string256_from_cstr_881A5020(Q5sPresCaStr *self, const char *text);
extern void ts4_byte_string_assign_8816D090(Q5sPresCaStr *dst, Q5sPresCaStr *src);
extern int ts4_format_text(char *dst, int size, const char *fmt, ...);
extern const char lbl_880C1320[]; /* "" */
extern const char lbl_880DE3CC[]; /* "ApplauseLow" */
extern const char lbl_880DE3D8[]; /* "ApplauseAverage" */
extern const char lbl_880DE3E8[]; /* "ApplauseStrong" */
extern const char lbl_880DE3F8[]; /* "ApplauseWild" */
extern const char lbl_880DE408[]; /* "Root/Crowd/EndOfPoint/%s" */

/* 0x8888D930: "Root/Crowd/EndOfPoint/<applause name>" for the crowd's applause level (0..3). */
Q5sPresCaStr *ts4_crowd_applause_event_name_8888D930(Q5sPresCaStr *out, Q5sPresCaCrowd *crowd)
{
    char path[0x100] = { 0 };
    Q5sPresCaStr name;
    Q5sPresCaStr value;
    int level = crowd->state->applause_level;
    ts4_small_string256_from_cstr_881A5020(&name, lbl_880C1320);
    if (level <= 0) {
        ts4_small_string256_from_cstr_881A5020(&value, lbl_880DE3CC);
        ts4_byte_string_assign_8816D090(&name, &value);
    } else if (level == 1) {
        ts4_small_string256_from_cstr_881A5020(&value, lbl_880DE3D8);
        ts4_byte_string_assign_8816D090(&name, &value);
    } else if (level == 2) {
        ts4_small_string256_from_cstr_881A5020(&value, lbl_880DE3E8);
        ts4_byte_string_assign_8816D090(&name, &value);
    } else if (level >= 3) {
        ts4_small_string256_from_cstr_881A5020(&value, lbl_880DE3F8);
        ts4_byte_string_assign_8816D090(&name, &value);
    }
    ts4_format_text(path, 0x100, lbl_880DE408, name.text);
    ts4_small_string256_from_cstr_881A5020(out, path);
    return out;
}
