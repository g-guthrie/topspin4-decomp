/* default.xex 0x82014530. Advance a two-word page and slot cursor.
   A slot of -1 advances the page. The critical section covers the
   lookup and the call on the selected entry. */
typedef unsigned long ts4_word;
extern void RtlEnterCriticalSection(ts4_word);
extern void RtlLeaveCriticalSection(ts4_word);
extern ts4_word ts4d_if_call_seq_RtlEnterCriticalSection_82014380(ts4_word,ts4_word);
ts4_word fn_82014530(ts4_word pool, ts4_word cursor)
{
    ts4_word byteOffset;
    int position;
    int previousPage;
    ts4_word pageIndex;
    ts4_word pageCount;
    ts4_word pages;
    ts4_word index;
    ts4_word page;
    unsigned short limit;
    unsigned short first;
    unsigned short tableOffset;
    ts4_word layout;
    unsigned int slot;

    RtlEnterCriticalSection(pool);
    do {
        position = *(ts4_word *)((char *)(ts4_word)(cursor) + 4);
        if ((int)position == -1) {
            previousPage = *(ts4_word *)((char *)(ts4_word)(cursor) + 0);
            if ((int)previousPage == -1) {
                *(ts4_word *)((char *)(ts4_word)(cursor) + 0) = (ts4_word)0;
            } else {
                *(ts4_word *)((char *)(ts4_word)(cursor) + 0) = (ts4_word)(previousPage + 1);
            }
            *(ts4_word *)((char *)(ts4_word)(cursor) + 4) = (ts4_word)0;
        } else {
            *(ts4_word *)((char *)(ts4_word)(cursor) + 4) = (ts4_word)(position + 1);
        }
        pageIndex = *(ts4_word *)((char *)(ts4_word)(cursor) + 0);
        pageCount = *(ts4_word *)((char *)(ts4_word)(pool) + 32);
        if ((ts4_word)pageIndex >= (ts4_word)pageCount) {
            RtlLeaveCriticalSection((ts4_word)pool);
            return 0;
        }
        pages = *(ts4_word *)((char *)(ts4_word)(pool) + 28);
        index = *(ts4_word *)((char *)(ts4_word)(cursor) + 4);
        page = *(ts4_word *)((char *)(ts4_word)((pageIndex << 2)) + pages);
        limit = *(unsigned short *)((char *)(ts4_word)(page) + 8);
        if ((ts4_word)index < (ts4_word)limit) {
            first = *(unsigned short *)((char *)(ts4_word)(page) + 12);
            tableOffset = *(unsigned short *)((char *)(ts4_word)(page) + 4);
            layout = *(volatile ts4_word *)((char *)(ts4_word)(page) + 4);
            slot = *(unsigned char *)((char *)(ts4_word)((((index - first) << 2) + tableOffset)) + page);
            byteOffset = ((int)slot * (int)(layout & 0xffff));
            ts4d_if_call_seq_RtlEnterCriticalSection_82014380((ts4_word)pool, (ts4_word)((byteOffset + page) + 20));
            RtlLeaveCriticalSection((ts4_word)pool);
            return ((byteOffset + page) + 20);
        }
        *(ts4_word *)((char *)(ts4_word)(cursor) + 4) = (ts4_word)-1;
    } while (1);
}
