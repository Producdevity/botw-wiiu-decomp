#include "botw/paired_subtract.h"

extern "C" void* fn_03f45930(void* p, int i) { return *(char**)((char*)p + 8) + i * 48; }

extern "C" void fn_03f47f6c(unsigned int* output, const unsigned int* input) {
    output[0] = input[0];
    output[1] = input[1];
}

extern "C" void* fn_03f47f80(void* object) {
    return *(char**)((char*)object + 8) + ((*(int*)((char*)object + 4)) * 48);
}

extern "C" void fn_03f4e2a0(void* p, unsigned char v) { *((unsigned char*)p + 0) = v; }

extern "C" void fn_03f4e2a8(void* p, unsigned char v) { *((unsigned char*)p + 0) = v; }

extern "C" void* fn_03f4e358(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_03f4e37c(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}

extern "C" unsigned char fn_03f4e79c(void* p) { return *((unsigned char*)p + 0); }

extern "C" void* fn_03f4e7e0(void* p, int i) { return *(char**)((char*)p + 0) + i * 128; }

extern "C" int fn_03f4e7f0(unsigned value) {
    switch (value) {
    case 1:
        return 0;
    case 0:
        return 1;
    default:
        return -1;
    }
}

extern "C" void* fn_03f4e814(void* p, int i) { return *(char**)((char*)p + 0) + i * 48; }
