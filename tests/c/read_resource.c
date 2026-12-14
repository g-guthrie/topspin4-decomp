#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/xbox360/read_resource_887EF9B0.c"

const char lbl_880C1320[] = "fallback", lbl_880E4A70[] = "flag", lbl_880E4A8C[] = "value";
static struct { NmLdRes r; char name[8], desc[8]; } resource;
static NmLdG globals;
NmLdG *lbl_88D45B1C = &globals;
static unsigned present, reads, destroys;

void fn_88627EC0(void *obj, NmLdH h)
{
    assert(h.a == 7 && h.b == 9 && h.c == 11);
    memset(obj, 0, sizeof(NmLdSelf));
}

NmLdRes *ts4_glue_handle_resolve_88923530(u32 pool, NmLdH h, u32 hash)
{
    assert(pool == 11 && h.c == pool && hash == 0xA4F5EB6Bu);
    return &resource.r;
}

NmLdStr *ts4_assign_formatted_text(NmLdStr *s, const char *text)
{
    size_t n = strlen(text);
    s->p = malloc(n + 1);
    assert(s->p);
    memcpy(s->p, text, n + 1);
    s->last = s->p + n;
    s->end = s->last + 1;
    return s;
}

NmLdStr *ts4_string_assign_string_88150600(NmLdStr *dst, const NmLdStr *src)
{
    assert(src->end == src->last + 1);
    return ts4_assign_formatted_text(dst, src->p);
}

void ts4_destroy_owned_object(void *ptr)
{
    free(ptr);
    ++destroys;
}

static u8 has_flag(NmLdQ *query, const char *name)
{
    assert(query == globals.q && name == lbl_880E4A70);
    return (u8)present;
}

NmLdHandle *ts4_if_set_u32_off0_8862BE08(NmLdHandle *p, const char *name)
{
    assert(name == lbl_880E4A8C);
    p->obj = &resource;
    p->index = present ? 3 : 0xfffff;
    p->offset = 42;
    return p;
}

u32 ts4_if_get_u32_off0_8816CE90(NmLdHandle *p)
{
    assert(p->obj == &resource && p->index == 3);
    ++reads;
    return p->offset;
}

int main(void)
{
    NmLdQVt vt = {{0}, has_flag};
    NmLdQ query = {&vt};
    globals.q = &query;
    strcpy(resource.name, "name");
    strcpy(resource.desc, "desc");
    resource.r.v20 = 12;
    resource.r.v28 = 13;
    resource.r.v2c = 14;
    for (present = 0; present <= 1; ++present) {
        NmLdSelf obj;
        resource.r.name_off = present ? (int)sizeof(NmLdRes) - (int)offsetof(NmLdRes, name_off) : -1;
        resource.r.desc_off = present ? -1 : (int)sizeof(NmLdRes) + 8 - (int)offsetof(NmLdRes, desc_off);
        reads = destroys = 0;
        ts4_read_resource_887EF9B0(&obj, (NmLdH){7, 9, 11});
        assert(!strcmp(obj.name.p, present ? "name" : "fallback"));
        assert(!strcmp(obj.desc.p, present ? "fallback" : "desc"));
        assert(obj.v12c == 12 && obj.v1c4 == 13 && obj.v1c8 == 14);
        assert(obj.flag == present && obj.v238 == (present ? 42 : 1));
        assert(reads == present && destroys == 2);
        free(obj.name.p);
        free(obj.desc.p);
    }
    return 0;
}
