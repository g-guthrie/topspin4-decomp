typedef struct { float first, value; } Accumulator;
typedef struct { char reserved[16]; int ticks; } Sample;
extern const float lbl_88028C0C;
double fn_88565118(float);

void fn_8832CEC0(Accumulator *out, const Sample *sample, float scale)
{
    if (out && sample) {
        float value = (float)fn_88565118((float)sample->ticks * lbl_88028C0C);
        out->value += value * scale;
    }
}
