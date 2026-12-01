/* Path-name helpers of the engine resource tree (eng subsystem, Q5S round 3). */
#ifdef _MSC_VER
extern int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
#else
#include <string.h>
#endif

typedef struct Ts4PathBuilder { unsigned int first; unsigned int last; } Ts4PathBuilder;
extern const char lbl_880D2F00[];
extern void ts4_if_call_seq_u8_off824_8861B790(Ts4PathBuilder *b, int kind, const char *name);

/* 0x8861BB18: if name equals the lbl_880D2F00 string, push it with kind 1 when the builder is empty, else 15;
 * returns whether it matched. Two calls differing in one constant are tail-merged into `li r4,1; beq; li r4,15; bl`. */
unsigned char ts4_path_push_if_root_8861BB18(Ts4PathBuilder *b, const char *name)
{
    unsigned char is_root = strcmp(lbl_880D2F00, name) == 0;
    if (is_root == 1) {
        if (b->first == b->last)
            ts4_if_call_seq_u8_off824_8861B790(b, 1, name);
        else
            ts4_if_call_seq_u8_off824_8861B790(b, 15, name);
    }
    return is_root;
}
