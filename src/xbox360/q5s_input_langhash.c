/* Input/locale: hash of the localized string table for the console language (Swing_DLL.xex 0x88885E20).
 * Returns a one-word hash by value: default 0x629B9E5B, else one hash per XGetLanguage value 1..36. */
typedef unsigned int u32;

typedef struct Q5sLangHash { u32 hash; } Q5sLangHash;
int ts4_get_language_88581D40(void);

/* 0x88885E20 (0x27C) */
Q5sLangHash *ts4_language_table_hash_88885E20(Q5sLangHash *out)
{
    out->hash = 0x629B9E5Bu;
    switch (ts4_get_language_88581D40()) {
    case 1: out->hash = 0x49AC89D2u; break;
    case 2: out->hash = 0xA72FAD0Bu; break;
    case 3: out->hash = 0xCABF10C8u; break;
    case 4: out->hash = 0x5A873916u; break;
    case 5: out->hash = 0x359459D6u; break;
    case 6: out->hash = 0x94754BBBu; break;
    case 7: out->hash = 0xA12EED20u; break;
    case 8: out->hash = 0xFD5F3745u; break;
    case 9: out->hash = 0x795D6C80u; break;
    case 10: out->hash = 0x1423F4BCu; break;
    case 11: out->hash = 0x3A0A0247u; break;
    case 12: out->hash = 0x590A2082u; break;
    case 13: out->hash = 0x9515B8B7u; break;
    case 14: out->hash = 0x11618B91u; break;
    case 16: out->hash = 0x4C510D7Fu; break;
    case 17: out->hash = 0x896CAFC9u; break;
    case 18: out->hash = 0xD283B1E7u; break;
    case 19: out->hash = 0xDE18B6CAu; break;
    case 20: out->hash = 0xD5E6597Au; break;
    case 21: out->hash = 0x136F01ACu; break;
    case 22: out->hash = 0x29867C5Du; break;
    case 23: out->hash = 0xBCDEC84Bu; break;
    case 24: out->hash = 0x21127F2Eu; break;
    case 25: out->hash = 0x5A45AF9Fu; break;
    case 26: out->hash = 0x2F6A430Cu; break;
    case 27: out->hash = 0x2ED900F8u; break;
    case 29: out->hash = 0x343F90BAu; break;
    case 30: out->hash = 0xA063E470u; break;
    case 31: out->hash = 0x858EDF3Cu; break;
    case 32: out->hash = 0x818C5055u; break;
    case 33: out->hash = 0x5CE3945Au; break;
    case 35: out->hash = 0x7F8D6150u; break;
    case 36: out->hash = 0x057B4AD8u; break;
    }
    return out;
}
