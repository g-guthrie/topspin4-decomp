/* Swing_DLL.xex 0x88891310: expat xmltok.c initScan() - sniff the document encoding from the first one or
 * two bytes (BOMs, "<" in UTF-16, NUL bytes), bind *enc->encPtr to the detected encoding from the table
 * and continue with that encoding's scanner for the current state. Built with XML_DTD (no early
 * partial return for a single byte outside the content state). */
typedef struct Q5f2iXmlEncoding Q5f2iXmlEncoding;
typedef int (*Q5f2iXmlScanner)(const Q5f2iXmlEncoding *enc, const char *ptr, const char *end, const char **next);
struct Q5f2iXmlEncoding {
    Q5f2iXmlScanner scanners[4];
    Q5f2iXmlScanner literalScanners[2];
    void *sameName;
    void *nameMatchesAscii;
    void *nameLength;
    void *skipS;
    void *getAtts;
    void *charRefNumber;
    void *predefinedEntityName;
    void *updatePosition;
    void *isPublicId;
    void *utf8Convert;
    void *utf16Convert;
    int minBytesPerChar;
    char isUtf8;
    char isUtf16;
};
typedef struct Q5f2iXmlInitEncoding {
    Q5f2iXmlEncoding initEnc;
    const Q5f2iXmlEncoding **encPtr;
} Q5f2iXmlInitEncoding;

enum { ISO_8859_1_ENC = 0, US_ASCII_ENC, UTF_8_ENC, UTF_16_ENC, UTF_16BE_ENC, UTF_16LE_ENC };
enum { XML_PROLOG_STATE = 0, XML_CONTENT_STATE = 1 };
#define XML_TOK_NONE (-4)
#define XML_TOK_PARTIAL (-1)
#define XML_TOK_BOM 14
#define INIT_ENC_INDEX(enc) ((int)(enc)->initEnc.isUtf16)
#define XmlTok(enc, state, ptr, end, nextTokPtr) (((enc)->scanners[state])(enc, ptr, end, nextTokPtr))

int ts4_xml_init_scan_88891310(const Q5f2iXmlEncoding *const *encodingTable, const Q5f2iXmlInitEncoding *enc,
                               int state, const char *ptr, const char *end, const char **nextTokPtr);

int ts4_xml_init_scan_88891310(const Q5f2iXmlEncoding *const *encodingTable, const Q5f2iXmlInitEncoding *enc,
                               int state, const char *ptr, const char *end, const char **nextTokPtr)
{
    const Q5f2iXmlEncoding **encPtr;

    if (ptr == end)
        return XML_TOK_NONE;
    encPtr = enc->encPtr;
    if (ptr + 1 == end) {
        switch (INIT_ENC_INDEX(enc)) {
        case UTF_16_ENC:
        case UTF_16LE_ENC:
        case UTF_16BE_ENC:
            return XML_TOK_PARTIAL;
        }
        switch ((unsigned char)*ptr) {
        case 0xFE:
        case 0xFF:
        case 0xEF:
            if (INIT_ENC_INDEX(enc) == ISO_8859_1_ENC && state == XML_CONTENT_STATE)
                break;
            /* fall through */
        case 0x00:
        case 0x3C:
            return XML_TOK_PARTIAL;
        }
    } else {
        switch (((unsigned char)ptr[0] << 8) | (unsigned char)ptr[1]) {
        case 0xFEFF:
            if (INIT_ENC_INDEX(enc) == ISO_8859_1_ENC && state == XML_CONTENT_STATE)
                break;
            *nextTokPtr = ptr + 2;
            *encPtr = encodingTable[UTF_16BE_ENC];
            return XML_TOK_BOM;
        case 0x3C00:
            if ((INIT_ENC_INDEX(enc) == UTF_16BE_ENC || INIT_ENC_INDEX(enc) == UTF_16_ENC) && state == XML_CONTENT_STATE)
                break;
            *encPtr = encodingTable[UTF_16LE_ENC];
            return XmlTok(*encPtr, state, ptr, end, nextTokPtr);
        case 0xFFFE:
            if (INIT_ENC_INDEX(enc) == ISO_8859_1_ENC && state == XML_CONTENT_STATE)
                break;
            *nextTokPtr = ptr + 2;
            *encPtr = encodingTable[UTF_16LE_ENC];
            return XML_TOK_BOM;
        case 0xEFBB:
            if (state == XML_CONTENT_STATE) {
                int e = INIT_ENC_INDEX(enc);
                if (e == ISO_8859_1_ENC || e == UTF_16BE_ENC || e == UTF_16LE_ENC || e == UTF_16_ENC)
                    break;
            }
            if (ptr + 2 == end)
                return XML_TOK_PARTIAL;
            if ((unsigned char)ptr[2] == 0xBF) {
                *nextTokPtr = ptr + 3;
                *encPtr = encodingTable[UTF_8_ENC];
                return XML_TOK_BOM;
            }
            break;
        default:
            if (ptr[0] == '\0') {
                if (state == XML_CONTENT_STATE && INIT_ENC_INDEX(enc) == UTF_16LE_ENC)
                    break;
                *encPtr = encodingTable[UTF_16BE_ENC];
                return XmlTok(*encPtr, state, ptr, end, nextTokPtr);
            } else if (ptr[1] == '\0') {
                if (state == XML_CONTENT_STATE)
                    break;
                *encPtr = encodingTable[UTF_16LE_ENC];
                return XmlTok(*encPtr, state, ptr, end, nextTokPtr);
            }
            break;
        }
    }
    *encPtr = encodingTable[(int)INIT_ENC_INDEX(enc)];
    return XmlTok(*encPtr, state, ptr, end, nextTokPtr);
}
