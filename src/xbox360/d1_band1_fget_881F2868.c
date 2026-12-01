/* Swing_DLL.xex 0x881F2868-0x881F3308, executable version 0.0.0.3. */
typedef unsigned char u8;
typedef unsigned int u32;

extern char *ts4_flagsec_payload_881F5D60(void *key);

float ts4_get_float_field_881F2868(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 0);
    return v.f;
}

float ts4_get_float_field_881F28F0(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 4);
    return v.f;
}

float ts4_get_float_field_881F2978(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 8);
    return v.f;
}

float ts4_get_float_field_881F2A00(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 12);
    return v.f;
}

float ts4_get_float_field_881F2A88(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 16);
    return v.f;
}

float ts4_get_float_field_881F2B10(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 20);
    return v.f;
}

float ts4_get_float_field_881F2B98(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 24);
    return v.f;
}

float ts4_get_float_field_881F2C20(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 28);
    return v.f;
}

float ts4_get_float_field_881F2CA8(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 32);
    return v.f;
}

float ts4_get_float_field_881F2D30(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 36);
    return v.f;
}

float ts4_get_float_field_881F2DB8(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 40);
    return v.f;
}

float ts4_get_float_field_881F2E40(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 44);
    return v.f;
}

float ts4_get_float_field_881F2EC8(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 48);
    return v.f;
}

float ts4_get_float_field_881F2F50(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 52);
    return v.f;
}

float ts4_get_float_field_881F2FD8(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 56);
    return v.f;
}

float ts4_get_float_field_881F3060(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 60);
    return v.f;
}

float ts4_get_float_field_881F30E8(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 64);
    return v.f;
}

float ts4_get_float_field_881F3170(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 68);
    return v.f;
}

float ts4_get_float_field_881F31F8(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 72);
    return v.f;
}

float ts4_get_float_field_881F3280(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 76);
    return v.f;
}

float ts4_get_float_field_881F3308(void *unused, void *key)
{
    union { int i; float f; } v;
    (void)unused;
    v.i = *(int *)(ts4_flagsec_payload_881F5D60(key) + 80);
    return v.f;
}
