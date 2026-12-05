#include "botw/paired_subtract.h"

extern "C" void* fn_0432044c(void* p, int i) { return *(char**)((char*)p + 0) + i * 48; }

extern "C" void* fn_04320aa8(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" FloatPair* fn_04321420(FloatPair* output, const FloatPair* left,
                                  const FloatPair* right) {
    const FloatPair left_0 = left[0];
    const FloatPair right_0 = right[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
    return output;
}

extern "C" FloatPair __PS_ADD(FloatPair, FloatPair) __attribute__((const));

extern "C" FloatPair* fn_04321464(FloatPair* output, const FloatPair* left,
                                  const FloatPair* right) {
    const FloatPair left_0 = left[0];
    const FloatPair right_0 = right[0];
    const FloatPair left_1 = left[1];
    const FloatPair sum_2 = __PS_ADD(left_1, right_0);
    output[0] = __PS_ADD(left_0, right_0);
    output[1] = sum_2;
    return output;
}

extern "C" unsigned char data_105bb110[];

extern "C" void* fn_04321484() { return data_105bb110; }

extern "C" unsigned fn_04326878(void* p) { return *(unsigned*)((char*)p + 36); }

extern "C" void* fn_04326880(void* p, int i) { return *(char**)((char*)p + 0) + i * 8; }

extern "C" unsigned fn_04326890(void* p) { return *(unsigned*)((char*)p + 40); }
