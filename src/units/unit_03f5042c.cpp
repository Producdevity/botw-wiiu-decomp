#include "botw/paired_subtract.h"

extern "C" void* fn_03f50448(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ Pair;

extern "C" Pair __PS_ADD(Pair, Pair) __attribute__((const));

extern "C" void fn_03f5049c(void* object, void* other, void* third) {
    *(Pair*)object = __PS_ADD(*(Pair*)other, *(Pair*)third);
}

extern "C" unsigned fn_03f50508(void* p) { return *(unsigned*)((char*)p + 4); }

namespace {
struct InferredObject {
    unsigned char padding_0[8];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_03f50510(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x3fffffffu);
}

extern "C" void fn_03f5051c(void* p) { *(int*)((char*)p + 4) = 0; }
