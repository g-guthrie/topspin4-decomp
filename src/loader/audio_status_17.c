typedef unsigned long ts4_word;

extern char lbl_83531690[];
ts4_word fn_8316F128();
ts4_word fn_831A1790();
ts4_word fn_831BAFE8(ts4_word, float, ts4_word);
ts4_word ts4_get_u32_off0_831A1230();
ts4_word ts4_set_u32_off0_831BAF08(ts4_word, ts4_word, ts4_word, ts4_word);
ts4_word ts4l_if_call_seq_fn_831760C8_831766A0();
ts4_word ts4l_if_call_seq_u32_offc_831BB1B8();
void ts4l_pool_free_83180808(ts4_word);
void ts4l_pool_free_83188F68(ts4_word);

typedef ts4_word (*object_call)(ts4_word);

/* Attach the initialized child to the owner. Release it on setup failure. */
ts4_word fn_8318A860(ts4_word owner, ts4_word parent, ts4_word settings,
                      ts4_word first, ts4_word second)
{
    ts4_word child, storage;
    int status;

    *(ts4_word *)(owner + 4) = settings;
    *(ts4_word *)owner = parent;
    storage = fn_8316F128((ts4_word)lbl_83531690, 28, 0x20970005, 0);
    child = storage ? ts4_set_u32_off0_831BAF08(storage, first, second,
                              *(ts4_word *)(settings + 60)) : 0;
    *(ts4_word *)(owner + 8) = child;
    if (!child) {
        status = 0x8007000E;
    } else {
        status = fn_831BAFE8(child, *(float *)(settings + 72), 0);
        if (status < 0) {
            child = *(ts4_word *)(owner + 8);
            if (child) {
                ts4l_if_call_seq_u32_offc_831BB1B8(child);
                ts4l_pool_free_83188F68(child);
                *(ts4_word *)(owner + 8) = 0;
            }
        }
    }
    return status;
}

/* Allocate and append a value and its mode. */
ts4_word fn_83176A78(ts4_word owner, ts4_word flag, ts4_word width, ts4_word value)
{
    ts4_word mode;
    ts4_word record = fn_8316F128((ts4_word)lbl_83531690, 8, 0x20970002, 0);
    if (!record)
        return 0x8007000E;
    mode = flag == 0;
    if ((int)mode == 1 && width == 32)
        mode = 2;
    *(ts4_word *)record = value;
    *(ts4_word *)(record + 4) = mode;
    return ts4l_if_call_seq_fn_831760C8_831766A0(owner + 228, record) ? 0 : 0x8007000E;
}

/* Mode 2 posts a type-3 request. Other modes pass the value directly. */
ts4_word fn_83181A88(ts4_word owner, ts4_word value)
{
    ts4_word object = owner + 28;
    int status;
    (*(object_call **)(object))[2](object);
    if (*(int *)(*(ts4_word *)(owner + 72) + 128) == 2) {
        ts4_word request = fn_8316F128((ts4_word)lbl_83531690, 16, 0x20970006, 0);
        if (!request) {
            status = 0x8007000E;
        } else {
            *(ts4_word *)(request + 4) = value;
            *(ts4_word *)(request + 8) = 0;
            *(ts4_word *)request = 3;
            *(ts4_word *)(request + 12) = 0;
            status = ts4_get_u32_off0_831A1230(*(ts4_word *)(owner + 76), request);
            if (status < 0)
                ts4l_pool_free_83180808(request);
        }
    } else {
        status = fn_831A1790(*(ts4_word *)(owner + 76), value);
    }
    (*(object_call **)(object))[5](object);
    return status;
}
