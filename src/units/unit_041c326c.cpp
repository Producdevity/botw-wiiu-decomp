#include "botw/paired_subtract.h"

extern "C" void fn_041c2170(const void* p, void* q) {
    *(float*)((char*)q + 0) = *(const float*)((const char*)p + 0);
}

extern "C" void* fn_041c22a8(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_041c22f0(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}

extern "C" FloatPair __PS_MERGE01(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_041c2488(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair left_0 = left[0];
    const FloatPair right_0 = right[0];
    const FloatPair result_1 = __PS_MERGE01(left_0, right_0);
    output[0] = result_1;
    const FloatPair right_1 = right[1];
    const FloatPair left_1 = left[1];
    const FloatPair result_2 = __PS_MERGE01(right_1, left_1);
    output[1] = result_2;
}

extern "C" void fn_041c24ac(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair result_1 = __PS_MERGE01(right_0, left_0);
    output[0] = result_1;
    const FloatPair right_1 = right[1];
    const FloatPair left_1 = left[1];
    const FloatPair result_2 = __PS_MERGE01(right_1, left_1);
    output[1] = result_2;
}

typedef __vec2x32float__ Pair;

extern "C" Pair __PS_ADD(Pair, Pair) __attribute__((const));

extern "C" void fn_041c2650(void* object, void* other, void* third) {
    *(Pair*)object = __PS_ADD(*(Pair*)other, *(Pair*)third);
}

extern "C" void fn_041c2708(__vec2x32float__* output, const __vec2x32float__* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
    output[3] = input[3];
    output[4] = input[4];
    output[5] = input[5];
}

extern "C" void fn_041c273c() {}

extern "C" unsigned char* fn_041c2740(unsigned char* object) { return object + 16; }

extern "C" void* fn_041c2748(void* p) { return (char*)p + 32; }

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

extern "C" void fn_041c2750(InferredOutput* output, const InferredInput* input) {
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

extern "C" FloatPair __PS_MERGE00(FloatPair, FloatPair);

extern "C" FloatPair __PS_MERGE01(FloatPair, FloatPair);

extern "C" FloatPair __PS_MERGE11(FloatPair, FloatPair);

extern "C" void fn_041c2ae4(const FloatPair* input, FloatPair* output) {
    const FloatPair input_0 = input[0];
    const FloatPair output_0 = output[0];
    const FloatPair result_1 = __PS_MERGE00(input_0, input_0);
    const FloatPair result_2 = __PS_MERGE01(result_1, output_0);
    output[0] = result_2;
    const FloatPair input_0_after_1 = input[0];
    const FloatPair output_2 = output[2];
    const FloatPair result_3 = __PS_MERGE11(input_0_after_1, input_0_after_1);
    const FloatPair result_4 = __PS_MERGE00(output_2, result_3);
    output[2] = result_4;
    const FloatPair input_1 = input[1];
    const FloatPair output_5 = output[5];
    const FloatPair result_5 = __PS_MERGE00(input_1, input_1);
    const FloatPair result_6 = __PS_MERGE01(result_5, output_5);
    output[5] = result_6;
}
