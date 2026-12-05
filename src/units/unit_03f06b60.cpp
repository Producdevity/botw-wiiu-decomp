#include "botw/paired_subtract.h"

extern "C" void* fn_03f04d88(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ Pair;

extern "C" Pair __PS_MUL(Pair, Pair) __attribute__((const));

extern "C" void fn_03f04e28(void* object, void* other, void* third) {
    *(Pair*)object = __PS_MUL(*(Pair*)other, *(Pair*)third);
}

extern "C" void* fn_03f04e3c(void* p, int i) { return *(char**)((char*)p + 0) + i * 16; }

extern "C" unsigned fn_03f04e4c(void* p) { return *(unsigned*)((char*)p + 4); }
