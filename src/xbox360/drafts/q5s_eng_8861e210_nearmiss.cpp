/* nearmiss: 3 real instructions off (21 shifted); target loads s.last then s.first straight into r29 (lwz r11,0x54; lwz r29,0x50; subf r10,r29,r11); every form tried loads first into r11 and copies (mr r29,r11) or reloads after memcpy. Tried: dtor class, explicit local, size() member, sret ctor, volatile pointer. Later finding: reading first through `u16 *volatile *pf = &s.first; first = *pf;` gives the direct load but swaps r29/r30 between text and first (6 off); declaration order, alias of text, const local and perm_auto --targeted 95 s did not swap them back. check: fn_check_ltcg --flags /Oc --include ts4_wstr_ctor_cstr_881AB4F0 --include ts4_destroy_owned_object --context src/xbox360/q5s_eng_wstr_from_cstr.c --context flags(/Ob1):src/xbox360/fk2_000.c --context src/xbox360/cx26_core_b.c --context src/xbox360/pp1_pool_primer.c */
/* eng r10: 0x8861E210 asks a service (vtable slot 0x2C) for the record named by a key and, when it is a
   string record (type 0x9EDE2887), overwrites its 0x200-byte buffer with at most 255 wide characters. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#ifdef _MSC_VER
extern "C" void *memcpy(void *, const void *, unsigned int);
#pragma function(memcpy)
#else
#include <string.h>
#endif
struct Q5sEngWnRec { int off; u32 type; };
struct Q5sEngWnOut {
    u32 f0;
    Q5sEngWnRec *rec;
    u32 f8;
    u32 fc;
    u32 f10;
    Q5sEngWnOut() { f8 = 0; f10 = 0; fc = 0xFFFFF; }
};
struct Q5sEngWnSvc {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28();
    virtual bool lookup(u32 *name, Q5sEngWnOut *out);
};
struct Q5sEngWnStr { u16 *first; u16 *last; u16 *end; };
extern "C" {
void *ts4_memset(void *dst, int c, u32 n);
Q5sEngWnStr *ts4_wstr_ctor_cstr_881AB4F0(Q5sEngWnStr *s, const u16 *text);
void ts4_destroy_owned_object(void *p);
}

extern "C" bool ts4_svc_wname_set_8861E210(Q5sEngWnSvc *svc, u32 *name, const u16 *text)
{
    Q5sEngWnOut out;
    if (svc->lookup(name, &out)) {
        Q5sEngWnRec *r = out.rec;
        if (r->type == 0x9EDE2887u) {
            char *buf = (char *)r + r->off;
            Q5sEngWnStr s;
            u16 *first;
            u32 n;
            ts4_memset(buf, 0, 0x200);
            ts4_wstr_ctor_cstr_881AB4F0(&s, text);
            n = (u32)(s.last - s.first);
            first = s.first;
            if (n >= 0xff)
                n = 0xff;
            memcpy(buf, text, n * 2);
            ts4_destroy_owned_object(first);
        }
        return true;
    }
    return false;
}
