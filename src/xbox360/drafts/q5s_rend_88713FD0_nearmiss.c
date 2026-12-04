/* nearmiss: g1 56 off, size 0xe0 vs 0xe4 (g2-g5 similar); tail-recursive child lookup + cached kind scan; blocker: target keeps self in r11 with a dead mr r10,r7 copy of kids.begin, loads end (+0x40) before begin (+0x3C) and hoists the data (+0x28) load before the cached == -1 test. Middle scan already aligned. Likely an inlined C++ vector accessor (size() then operator[]) not yet typed; sibling 0x88713F18 is also open. */
#include "include/ts4/containers.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Item58 { char pad[0xC]; u32 kind; char pad10[0x48]; } Item58;
typedef struct Data { char pad[0x48]; Ts4RelArray items; } Data;
typedef struct DataRef { Data *p; } DataRef;
typedef struct NodeVec { struct Node *begin, *end; } NodeVec;
typedef struct Node {
    char pad[0x1C]; u8 disabled_1c; char pad1d[3]; int cached_20; char pad24[4]; DataRef data; char pad2c[0x10];
    NodeVec kids; char pad44[0x48];
} Node;
static __inline Item58 *items_begin(Ts4RelArray *a) { Item58 *p = 0; if (a->offset != -1) p = (Item58 *)((char *)a + a->offset); return p; }
static __inline Item58 *items_end(Ts4RelArray *a) { Item58 *p = 0; if (a->offset != -1) p = (Item58 *)((char *)a + a->offset) + a->count; return p; }
static __inline int node_count(Node *n) { return n->kids.end - n->kids.begin; }
int g1(Node *self, int index)
{
    if (index != -1) return g1(&self->kids.begin[(u32)index % node_count(self)], 0);
    if (self->disabled_1c) return 0;
    {
    DataRef d = self->data;
    if (self->cached_20 == -1) {
        Ts4RelArray *a = &d.p->items;
        Item58 *end = items_end(a);
        Item58 *it;
        for (it = items_begin(a); end != it; it++) {
            if (it->kind == 0x4B2B0175u) {
                self->cached_20 = 1;
                return 1;
            }
        }
        self->cached_20 = 0;
    }
    }
    return self->cached_20;
}
int g2(Node *self, int index)
{
    if (index != -1) { NodeVec v = self->kids; return g2(&v.begin[(u32)index % (v.end - v.begin)], 0); }
    if (self->disabled_1c) return 0;
    {
    DataRef d = self->data;
    if (self->cached_20 == -1) {
        Ts4RelArray *a = &d.p->items;
        Item58 *end = items_end(a);
        Item58 *it;
        for (it = items_begin(a); end != it; it++) {
            if (it->kind == 0x4B2B0175u) {
                self->cached_20 = 1;
                return 1;
            }
        }
        self->cached_20 = 0;
    }
    }
    return self->cached_20;
}
int g3(Node *self, int index)
{
    if (index != -1) { int n = self->kids.end - self->kids.begin; Node *b = self->kids.begin; return g3(&b[(u32)index % n], 0); }
    if (self->disabled_1c) return 0;
    {
    DataRef d = self->data;
    if (self->cached_20 == -1) {
        Ts4RelArray *a = &d.p->items;
        Item58 *end = items_end(a);
        Item58 *it;
        for (it = items_begin(a); end != it; it++) {
            if (it->kind == 0x4B2B0175u) {
                self->cached_20 = 1;
                return 1;
            }
        }
        self->cached_20 = 0;
    }
    }
    return self->cached_20;
}
int g4(Node *self, int index)
{
    if (index != -1) { Node *e = self->kids.end; Node *b = self->kids.begin; return g4(b + (u32)index % (e - b), 0); }
    if (self->disabled_1c) return 0;
    {
    DataRef d = self->data;
    if (self->cached_20 == -1) {
        Ts4RelArray *a = &d.p->items;
        Item58 *end = items_end(a);
        Item58 *it;
        for (it = items_begin(a); end != it; it++) {
            if (it->kind == 0x4B2B0175u) {
                self->cached_20 = 1;
                return 1;
            }
        }
        self->cached_20 = 0;
    }
    }
    return self->cached_20;
}
int g5(Node *self, int index)
{
    if (index != -1) { u32 i = (u32)index % node_count(self); return g5(&self->kids.begin[i], 0); }
    if (self->disabled_1c) return 0;
    {
    DataRef d = self->data;
    if (self->cached_20 == -1) {
        Ts4RelArray *a = &d.p->items;
        Item58 *end = items_end(a);
        Item58 *it;
        for (it = items_begin(a); end != it; it++) {
            if (it->kind == 0x4B2B0175u) {
                self->cached_20 = 1;
                return 1;
            }
        }
        self->cached_20 = 0;
    }
    }
    return self->cached_20;
}
