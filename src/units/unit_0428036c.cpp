#include "botw/paired_subtract.h"

extern "C" int fn_0428035c(void* object, void* other) {
    return (*(int*)((char*)object + 12)) - (*(int*)((char*)other + 16));
}

extern "C" float data_104351f0;

extern "C" void fn_042803cc(void* object) {
    float value = data_104351f0;
    *(float*)((char*)object + 16) = value;
    *(float*)((char*)object + 20) = value;
}

extern "C" int fn_042803e0(void* object) { return (*(unsigned char*)((char*)object + 24)) >> 1; }

extern "C" void* fn_042857c0(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_042857e4(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}

extern "C" unsigned char data_105bb110[];

extern "C" void* fn_04285a00() { return data_105bb110; }

extern "C" unsigned char data_105bb120[];

extern "C" void* fn_04285a0c() { return data_105bb120; }

extern "C" unsigned char fn_04285d6c(void* p) { return *((unsigned char*)p + 0); }

// Observed behavior: select float by ordered less-than comparison. Original types and names are
// unknown.
extern "C" float fn_04285d74(float left, float right) { return left < right ? left : right; }

extern "C" float fn_04285d80(float x, float y) { return y < x ? x : y; }
