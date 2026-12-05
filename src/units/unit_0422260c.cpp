#include "botw/paired_subtract.h"

extern "C" void fn_0422228c(__vec2x32float__* output, float x, float y, float z, float w) {
    const __vec2x32float__ first = {x, y};
    const __vec2x32float__ second = {z, w};
    output[0] = first;
    output[1] = second;
}

extern "C" void* fn_042222a0(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_042222c4(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}
