/*
 * Ported from the StreamyUnkle fork (PR #11), src/xbox360/matched/script_family_d01_887926d8.c.
 * Only the functions main did not already match are kept; callee and global
 * names follow config/54540859/symbols.txt, and the script argument helpers use
 * main's non-volatile idiom (cx31_script_a.c).
 */
typedef unsigned char ts4_u8;
typedef unsigned short ts4_u16;
typedef unsigned int ts4_u32;
typedef int ts4_s32;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline __attribute__((unused))
#endif

typedef struct Val { int type; ts4_u32 reserved; union { int integer; double number; } value; ts4_u8 pad[0x28]; } Val;
typedef struct Args { ts4_u8 reserved[0x380]; Val *items; ts4_u32 count; } Args;
typedef struct Ctx { ts4_u8 reserved[0x10]; Args *args; } Ctx;
extern Val *g_ts4_default_script_value;
extern double g_ts4_script_constants[];

INL Val *arg_at(Args *a, ts4_u32 i)
{
    if (a->count > i) {
        return &a->items[i];
    }
    return g_ts4_default_script_value;
}

INL double arg_number(Val *v)
{
    if (v->type == 4) {
        return v->value.number;
    } else if (v->type == 1) {
        return v->value.integer;
    }
    return g_ts4_script_constants[11];
}

extern ts4_u8 *g_ts4_title_server;
extern const char lbl_880EC234[];
void ts4_label_init_88151F20(void *request, const char *path, ts4_u32 capacity);
void fn_889B1588(void *server, void *request, ts4_u32 zero);
typedef struct ts4_title_request {
    ts4_u8 head[0x2AC];
    ts4_u32 value;
    ts4_u32 magic;
    ts4_u8 tail[0x10];
} ts4_title_request;

/* Registered as TitleServer_DownloadPlayerInfo. 0x887926D8-0x88792820. A2(0) N U, A2(1) N U; guarded request. R=0. */
ts4_u32 ts4_script_title_server_download_player_info_887926D8(Ctx *context)
{
    ts4_u32 kind = (ts4_u32)(arg_number(arg_at(context->args, 0)));
    double number = arg_number(arg_at(context->args, 1));
    ts4_u8 *server = g_ts4_title_server;
    if (server != 0 && kind == 0x6C3656ADu) {
        ts4_title_request request;
        ts4_label_init_88151F20(&request, lbl_880EC234, 100000);
        request.value = (ts4_u32)(number);
        request.magic = 12345;
        fn_889B1588(server, &request, 0);
    }
    return 0;
}
