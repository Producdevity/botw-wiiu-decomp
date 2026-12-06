#include "botw/paired_subtract.h"

extern "C" void* fn_04130464(void* p, int offset) { return (char*)p + offset; }

extern "C" void* fn_0413046c(void* p, int offset) { return (char*)p + offset; }

extern "C" void fn_041307c0(__vec2x32float__* output, const float* input) {
    const __vec2x32float__ pair_0 = {input[0], input[1]};
    output[0] = pair_0;
}

extern "C" void fn_041307d4(const void* p, void* q) {
    *(float*)((char*)q + 0) = *(const float*)((const char*)p + 0);
}

typedef __vec2x32float__ Pair;

extern "C" void fn_041307e0(void* object, void* other) {
    const float scalar = *(float*)other;
    const Pair splat = {scalar, scalar};
    *(Pair*)object = splat;
}

extern "C" void fn_04130864(const __vec2x32float__* input, __vec2x32float__* output) {
    output[0] = input[0];
    output[1] = input[1];
}

extern "C" void fn_041308ac(void* object, void* other) { *(Pair*)other = *(Pair*)object; }

extern "C" void* fn_0414926c(void* p, int i) { return *(char**)((char*)p + 0) + i * 32; }

extern "C" void* fn_04149700(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" FloatPair* fn_0414a078(FloatPair* output, const FloatPair* left,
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

extern "C" FloatPair* fn_0414a0bc(FloatPair* output, const FloatPair* left,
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

extern "C" void* fn_0414a0dc() { return data_105bb110; }

extern "C" void* fn_0414f910(void* p, int i) { return *(char**)((char*)p + 0) + i * 8; }

extern "C" void fn_04158488() {}

struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

namespace {
struct Allocator {
    void* const* vtable;
};

struct ThreadContext {
    unsigned char unknown_0[0x2C];
    Allocator* allocator;
};
} // namespace

extern "C" void fn_0415848c(int object) {
    Allocator* allocator;

    if (object == 0) {
        allocator = reinterpret_cast<ThreadContext*>(*fn_0434d168(data_1045cc14))->allocator;
        ((int (*)(Allocator*, int))allocator->vtable[5])(allocator, 8);
    }
}
