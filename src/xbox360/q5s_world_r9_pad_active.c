/* World pad queries (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldPad_Globals { u8 pad000[0x234]; void *pads; } Q5sWorldPad_Globals;
typedef struct Q5sWorldPad_Rec { u8 pad00[0x1a]; u8 active; } Q5sWorldPad_Rec;

extern Q5sWorldPad_Globals *lbl_88D45B1C;
extern Q5sWorldPad_Rec *ts4_pad_record_find_88614938(void *pads, int id);
extern u8 ts4_pad_is_guest_888CDF68(int id);
u8 ts4_world_pad_is_local_active_888D6608(void *self, int id);

/* 0x888D6608: the pad has a record, is not a guest and its record is active */
u8 ts4_world_pad_is_local_active_888D6608(void *self, int id)
{
    Q5sWorldPad_Rec *rec;
    u8 r = 0;
    (void)self;
    if (id != -1) {
        rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, id);
        if (rec != 0)
            r = !ts4_pad_is_guest_888CDF68(id) && rec->active != 0;
    }
    return r;
}
