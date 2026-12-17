/* Swing 886C7DD8. Test the sign of (delay + 20) - remaining Idle time.
 * Keeping a single exit and the literal threshold preserves the Xbox
 * branch layout and the original floating-point operand order. */
typedef struct Q5AnimHashRef { unsigned int hash; } Q5AnimHashRef;
typedef struct Q5AnimEnt { char p[0x28]; float end; char q[0x40]; Q5AnimHashRef *name; } Q5AnimEnt;
typedef struct Q5AnimLay { char p[0x18]; float time; char q[0x40]; Q5AnimEnt **ents; } Q5AnimLay;
typedef struct Q5AnimHolder { char p[0x30]; Q5AnimLay lay; } Q5AnimHolder;
typedef struct Q5AnimUser { char p[0x28]; Q5AnimHolder *h; } Q5AnimUser;
typedef union Q5FBits { float f; unsigned short h[2]; } Q5FBits;
int ts4_anim_layer_index_886C66C0(Q5AnimLay *l);
int fn_886C7DD8(Q5AnimUser *u, float t)
{
    Q5AnimHolder *h = u->h;
    int r = 0;
    int i = ts4_anim_layer_index_886C66C0(&h->lay);
    Q5AnimEnt *e;
    Q5FBits d;
    if (i != -1) {
        e = h->lay.ents[i];
        if (e->name->hash == 0x7C161A2Bu) {
            d.f = (t + 20.0f) - (e->end - h->lay.time);
            r = d.h[0] >> 15;
        }
    }
    return r;
}
