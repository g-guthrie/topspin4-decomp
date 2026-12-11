/* Swing_DLL.xex 0x88907090 (pub): resolve four named values from service 0xE2AE8939 (the caller's name and
 * three fixed names) and take over the main thread in worker mode with them; never returns. Plain route. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5F2J_NORETURN __declspec(noreturn)
#else
#define Q5F2J_NORETURN
#define __forceinline inline
#endif
typedef struct Q5f2jId { u32 v; } Q5f2jId;
extern void *ts4_find_service(Q5f2jId id);
extern u32 ts4_svc_name_get_88611620(void *svc, Q5f2jId name);
extern Q5F2J_NORETURN void ts4_pub_takeover_main_thread_88906EE8(int mode, u32 a, u32 b, u32 c, u32 d);
void ts4_pub_takeover_with_named_values_88907090(Q5f2jId name);
static __forceinline Q5f2jId q5f2j_id(u32 v)
{
    Q5f2jId id;
    id.v = v;
    return id;
}
void ts4_pub_takeover_with_named_values_88907090(Q5f2jId name)
{
    void *svc = ts4_find_service(q5f2j_id(0xE2AE8939));
    u32 a = ts4_svc_name_get_88611620(svc, name);
    u32 b = ts4_svc_name_get_88611620(svc, q5f2j_id(0x8EDC53D2));
    u32 c = ts4_svc_name_get_88611620(svc, q5f2j_id(0xBA6D9284));
    u32 d = ts4_svc_name_get_88611620(svc, q5f2j_id(0xA41B67DC));
    ts4_pub_takeover_main_thread_88906EE8(1, a, b, c, d);
}
