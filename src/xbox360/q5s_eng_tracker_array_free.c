/*
 * q5s_eng_tracker_array_free: owner +0x0C holds a new[]-allocated array of Ts4Tracker (0x98 stride, count at
 * ptr-4). 0x88262730 runs the inlined element dtors back to front (only the two vptr stores of ~Ts4Tracker:
 * ts4_vtbl_Q5sTrackerItem880F3798 at +0x00, ts4_vtbl_Ts4TrackerShell880D6B70 at +0x08), frees the block
 * from its header through ts4_registry_dispatch_888860A0 and clears the pointer and count.
 * No virtual dispatch: a C++ `delete[]` of the shared class calls the vector deleting dtor through the vtable, so
 * the original is the explicit loop. Null test is signed (cmpwi). MATCH (LTCG, registry dispatch /Ob1 context).
 */
#include "include/ts4/ts4.h"
#include "include/ts4/classes.h"
extern char ts4_vtbl_Ts4TrackerShell880D6B70[];
extern char ts4_vtbl_Q5sTrackerItem880F3798[];
extern void ts4_registry_dispatch_888860A0(void *p);
typedef struct Owner { char pad[0xc]; Ts4Tracker *arr; int n; } Owner;
void ts4_tracker_owner_free_88262730(Owner *o)
{
    Ts4Tracker *a = o->arr;
    if ((long)a != 0) {
        int *hdr = (int *)a - 1;
        int n = *hdr;
        Ts4Tracker *p = a + n;
        while (--n >= 0) {
            --p;
            p->vtbl = ts4_vtbl_Q5sTrackerItem880F3798;
            p->shell_vtbl = ts4_vtbl_Ts4TrackerShell880D6B70;
        }
        ts4_registry_dispatch_888860A0(hdr);
        o->arr = 0;
        o->n = 0;
    }
}
