#include "botw/paired_subtract.h"

extern "C" void fn_03f73340(void*, int);

extern "C" void fn_03f7332c(void* object) {
    fn_03f73340((char*)object + 24, *(int*)((char*)object + 44));
}

extern "C" void fn_03f73338(void* p, unsigned v) { *(unsigned*)((char*)p + 40) = v; }

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_03f73fb8(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}

extern "C" void* fn_03f74024(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ Pair;

extern "C" Pair __PS_ADD(Pair, Pair) __attribute__((const));

extern "C" void fn_03f741bc(void* object, void* other, void* third) {
    *(Pair*)object = __PS_ADD(*(Pair*)other, *(Pair*)third);
}

extern "C" void fn_03f741d0(const void* p, void* q) {
    *(float*)((char*)q + 0) = *(const float*)((const char*)p + 0);
}
