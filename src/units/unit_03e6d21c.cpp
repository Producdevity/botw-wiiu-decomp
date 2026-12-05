#include "botw/paired_subtract.h"

extern "C" void* fn_03e6d270(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_03e6d4dc(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}

extern "C" void fn_03e6d5cc(__vec2x32float__* first, __vec2x32float__* second) {
    __vec2x32float__ saved = first[0];
    first[0] = second[0];
    second[0] = saved;
}

extern "C" unsigned char data_105bb110[];

extern "C" void* fn_03e6d750() { return data_105bb110; }

extern "C" void fn_03e6d778(const void* p, void* q) {
    *(float*)((char*)q + 0) = *(const float*)((const char*)p + 0);
}

typedef __vec2x32float__ Pair;

extern "C" Pair __PS_DIV(Pair, Pair) __attribute__((const));

extern "C" void fn_03e6d7a0(void* object, void* other, void* third) {
    *(Pair*)object = __PS_DIV(*(Pair*)other, *(Pair*)third);
}

extern "C" float fn_03e6d7b4(float x, float y) { return y < x ? x : y; }

// Observed behavior: select float by ordered less-than comparison. Original types and names are
// unknown.
extern "C" float fn_03e6d7c0(float left, float right) { return left < right ? left : right; }
