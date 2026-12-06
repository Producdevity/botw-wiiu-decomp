#include "botw/paired_subtract.h"

namespace {
struct ReadValueSource {
    unsigned char unknown_0[16];
    int value;
};
} // namespace

extern "C" int fn_041598f0(void* context) {
    return static_cast<const ReadValueSource*>(context)->value;
}

extern "C" void fn_04159994(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" void fn_0415999c(void* object, float x, float y, float z) {
    *(float*)((char*)object + 60) = y;
    *(float*)((char*)object + 56) = z;
    *(float*)((char*)object + 64) = x;
}

extern "C" void* fn_041599ac(void* p) { return (char*)p + 32; }

extern "C" unsigned fn_0415a468(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" void fn_0415a470(__vec2x32float__* output, const __vec2x32float__* input) {
    output[10] = input[0];
    output[11] = input[1];
}

extern "C" void fn_0415b888(float* values, float value) { values[2] = value; }

extern "C" void fn_0415b898(void* p, float v) { *(float*)((char*)p + 16) = v; }

extern "C" int fn_0415bcb4(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 8);
}

extern "C" void fn_0415c1c4(float* values, float value) { values[2] = value; }

extern "C" void fn_0415c1d4(void* p, float v) { *(float*)((char*)p + 16) = v; }

extern "C" void fn_0415c1dc(void* object, void* other) {
    *(unsigned char*)((char*)object + 22) = *(unsigned char*)other;
}

typedef __vec2x32float__ Pair;

extern "C" void fn_0415f048(void* object, void* other) {
    const float scalar = *(float*)other;
    const Pair splat = {scalar, scalar};
    *(Pair*)object = splat;
}

extern "C" void* fn_0415f0b4(void* p) { return (char*)p + 32; }

extern "C" void* fn_0415f0bc(void* p) { return (char*)p + 48; }

extern "C" unsigned char data_105bb2c0[];

extern "C" void* fn_0415f34c() { return data_105bb2c0; }

extern "C" void* fn_0415f4cc(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

extern "C" void fn_0415f4f0(__vec2x32float__* output, const __vec2x32float__* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
    output[3] = input[3];
    output[4] = input[4];
    output[5] = input[5];
}

namespace {
struct InferredInput {
    float field_0;
    float field_4;
    unsigned char padding_8[8];
    __vec2x32float__ field_10;
    __vec2x32float__ field_18;
    __vec2x32float__ field_20;
    __vec2x32float__ field_28;
    __vec2x32float__ field_30;
    __vec2x32float__ field_38;
    __vec2x32float__ field_40;
    __vec2x32float__ field_48;
};
struct InferredOutput {
    float field_0;
    float field_4;
    unsigned char padding_8[8];
    __vec2x32float__ field_10;
    __vec2x32float__ field_18;
    __vec2x32float__ field_20;
    __vec2x32float__ field_28;
    __vec2x32float__ field_30;
    __vec2x32float__ field_38;
    __vec2x32float__ field_40;
    __vec2x32float__ field_48;
};
} // namespace

extern "C" void fn_0415f5e4(InferredOutput* output, const InferredInput* input) {
    output->field_0 = input->field_0;
    output->field_4 = input->field_4;
    output->field_10 = input->field_10;
    output->field_18 = input->field_18;
    output->field_20 = input->field_20;
    output->field_28 = input->field_28;
    output->field_30 = input->field_30;
    output->field_38 = input->field_38;
    output->field_40 = input->field_40;
    output->field_48 = input->field_48;
}

extern "C" void fn_0415f74c() {}

extern "C" void* fn_0415f750(void* p) { return (char*)p + 48; }

extern "C" void* fn_0415f758(void* p) { return (char*)p + 32; }

extern "C" void* fn_0415f760(void* p) { return (char*)p + 48; }

extern "C" Pair __PS_DIV(Pair, Pair) __attribute__((const));

extern "C" void fn_0415f7f4(void* object, void* other) {
    const Pair pair1 = *(Pair*)other;
    const Pair pair2 = *(Pair*)object;
    *(Pair*)object = __PS_DIV(pair2, pair1);
}

extern "C" unsigned char data_105c9b28[];

extern "C" void* fn_04161434() { return data_105c9b28; }
