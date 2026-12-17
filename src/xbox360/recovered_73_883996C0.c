typedef unsigned long ts4_word;

ts4_word fn_88399560(ts4_word object);

ts4_word fn_883996C0(ts4_word object, float value)
{
    *(float *)((char *)object + 20) = value * 3.0f;
    return fn_88399560(object);
}
