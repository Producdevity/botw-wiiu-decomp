#include "botw/zeroed_pair.h"

extern "C" bool fn_039060c8(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_039060d4(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0308e578(unsigned);

extern "C" int data_10337788;

namespace {
struct VtableValuePairInitTarget {
    int* vtable;
    int first;
    int second;
};
} // namespace

extern "C" void fn_03906114(void* memory) {
    VtableValuePairInitTarget* self = static_cast<VtableValuePairInitTarget*>(memory);
    if (self == 0) {
        self = static_cast<VtableValuePairInitTarget*>(fn_0308e578(0xC));
    }
    if (self != 0) {
        self->vtable = &data_10337788;
        self->first = 0;
        self->second = 0;
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[4];
    unsigned int value;
};
} // namespace

extern "C" void fn_03906160(InferredObject* object) { object->value += 1u; }
