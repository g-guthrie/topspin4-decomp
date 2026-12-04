/* nearmiss: 20 off (the two text temporaries take swapped stack slots, target got@0x60 magic@0x70; and gf/s saved registers swap r29/r28 with an extra mr); concrete blocker: frame-slot order of two same-typed ts4_text locals did not follow declaration order or construction order in C; needs the original C++ text class (ctor/dtor as members, likely std::string-like temporaries destroyed in reverse order) which is not yet a shared type */
/* Swing_DLL.xex glue 0x888714D0: read a reply header from a stream: four tag bytes that must spell the
 * reply magic (lbl_88C6D0E0, "RPLY"), then two words, then the body (0x88870C28). Returns 0 on a bad tag. */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct GlueStream GlueStream;
typedef struct GlueStreamVt {
    void *slot0;
    void (*read)(GlueStream *s, void *dst, u32 n);   /* +0x04 */
} GlueStreamVt;
struct GlueStream { GlueStreamVt *vt; };

extern void ts4_assign_formatted_text(Ts4Text *dst, const char *src);
extern void ts4_destroy_owned_object(char *s);
extern const char lbl_88C6D0E0[];
#ifdef _MSC_VER
int memcmp(const void *a, const void *b, unsigned int n);
#else
#include <string.h>
#endif
u32 ts4_get_u32_off0_88870C28(void *self, GlueStream *s);

static __inline u32 glue_text_size(const Ts4Text *t)
{
    return t->last - t->first;
}

u32 ts4_glue_reply_read_888714D0(void *self, GlueStream *s)
{
    char tag[5];
    int i;
    u8 ok;
    u32 w0;
    u32 w1;
    Ts4Text magic;
    Ts4Text got;
    char *gf;
    u32 gn;
    tag[0] = 0;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = 0;
    tag[4] = 0;
    for (i = 0; i < 4; i++)
        s->vt->read(s, &tag[i], 1);
    ts4_assign_formatted_text(&got, tag);
    ts4_assign_formatted_text(&magic, lbl_88C6D0E0);
    gf = got.first;
    gn = got.last - gf;
    ok = glue_text_size(&magic) == gn && memcmp(magic.first, gf, glue_text_size(&magic)) == 0;
    ts4_destroy_owned_object(magic.first);
    ts4_destroy_owned_object(gf);
    if (!ok)
        return 0;
    s->vt->read(s, &w0, 4);
    s->vt->read(s, &w1, 4);
    return ts4_get_u32_off0_88870C28(self, s);
}
