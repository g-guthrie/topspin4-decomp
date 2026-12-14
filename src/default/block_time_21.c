/* Launcher 0x82023188. Seed both timestamps from one system-time query. */
#ifdef _MSC_VER
typedef unsigned __int64 Time;
#else
typedef unsigned long long Time;
#endif
typedef unsigned long Word;
typedef struct { char pad[0x35]; unsigned char flags; unsigned short index; } Block;
void KeQuerySystemTime(void *);
void fn_8201EA20(Time, Word *);
int fn_82022B98(void *, void *, Word, Word);
int fn_82022890(void *, Block *, void *);

int fn_82023188(void *context, Block *block, Word arg)
{
    struct { Word converted[2]; Time now; } time;
    Word *fields = (Word *)block;
    int result;
    fields[6] = 0;
    fields[7] = 0;
    KeQuerySystemTime(&time.now);
    fn_8201EA20(time.now, time.converted);
    fields[16] = time.converted[0];
    fields[17] = time.converted[0];
    result = fn_82022B98(context, block, arg, 0);
    if (result >= 0)
        result = fn_82022890(context, block, 0);
    return result;
}
