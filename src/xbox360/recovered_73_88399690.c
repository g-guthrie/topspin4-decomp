typedef unsigned long ts4_word;

ts4_word fn_88399560(ts4_word object);

ts4_word fn_88399690(ts4_word object, float value)
{
    *(float *)((char *)object + 12) = value * 0.4f;
    return fn_88399560(object);
}
