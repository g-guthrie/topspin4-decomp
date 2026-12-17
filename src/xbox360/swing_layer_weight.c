/* A negative sign bit (including -0) selects the default weight. */
typedef struct Q5LayerCurve { char pad[0x50]; float weight; } Q5LayerCurve;
typedef struct Q5LayerDef { char pad[8]; Q5LayerCurve *curve; } Q5LayerDef;
typedef struct Q5Layer { char pad[4]; Q5LayerDef *def; } Q5Layer;
typedef struct Q5AnimStack { char pad[0x5c]; Q5Layer **layers; } Q5AnimStack;
typedef struct Q5AnimCfg { char pad[0x140]; float default_weight; } Q5AnimCfg;
typedef struct Q5AnimCfgHolder { char pad[0x48]; Q5AnimCfg *cfg; } Q5AnimCfgHolder;
typedef struct Q5AnimOwner { char pad[0x10]; Q5AnimCfgHolder *holder; } Q5AnimOwner;
typedef struct Q5AnimUser { char pad[8]; Q5AnimOwner *owner; Q5AnimStack *stack; } Q5AnimUser;
extern int ts4_anim_layer_index_886C66C0(Q5AnimStack *stack);
typedef union Q5FBits { float f; unsigned short h[2]; } Q5FBits;

/* Swing_DLL.xex 0x886C7C28 */
float fn_886C7C28(Q5AnimUser *u)
{
    float def = u->owner->holder->cfg->default_weight;
    Q5AnimStack *st = u->stack;
    int i = ts4_anim_layer_index_886C66C0(st);
    Q5FBits w;
    if (i == -1)
        return def;
    w.f = st->layers[i]->def->curve->weight;
    if (w.h[0] & 0x8000)
        return def;
    return w.f;
}
