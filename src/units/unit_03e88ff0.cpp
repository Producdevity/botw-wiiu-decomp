#include "botw/paired_subtract.h"

extern "C" void* fn_03e890e0(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_03e89128(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}

extern "C" unsigned fn_03e89c60(void* p, unsigned mask) { return *((unsigned char*)p + 0) & mask; }

struct __attribute__((aligned(16))) Block {
    __vec2x32float__ pairs[2];
};
extern "C" void fn_03e8a59c(Block* first, Block* second) {
    Block saved = *first;
    *first = *second;
    *second = saved;
}
