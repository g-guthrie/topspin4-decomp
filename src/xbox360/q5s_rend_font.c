/* Renderer font helpers. LTCG route, /Oc. */
typedef unsigned short u16;

typedef struct Ts4RendFont Ts4RendFont;
/* Two floats written per glyph by the font's virtual slot +0x24; their sum is the pen advance. */
typedef struct Ts4RendGlyphMetrics { float a, b; } Ts4RendGlyphMetrics;
typedef struct Ts4RendFontVt {
    void *slot_00[9];
    void (*glyph_metrics)(Ts4RendFont *font, u16 ch, Ts4RendGlyphMetrics *out);     /* +0x24 V 88778208 */
} Ts4RendFontVt;
struct Ts4RendFont { Ts4RendFontVt *vt; };

extern float g_ts4_event_value;     /* 0.0f */

/* 0x88778208: width of a zero-terminated UTF-16 string: the sum of both metrics of every glyph.
 * 0 for a null font. */
float ts4_rend_font_text_width_88778208(Ts4RendFont *font, const u16 *text)
{
    float w = g_ts4_event_value;
    if (font) {
        u16 c;
        while ((c = *text) != 0) {
            Ts4RendGlyphMetrics m;
            font->vt->glyph_metrics(font, c, &m);
            text++;
            w += m.a + m.b;
        }
    }
    return w;
}
