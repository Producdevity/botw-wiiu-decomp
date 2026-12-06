#include "botw/teardown.h"

extern "C" void fn_03a28f80(void* object, unsigned flags);

extern "C" void fn_03a28c70(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03a288a4(void*, void*, void*, void*);

extern "C" int data_1035b580;

namespace {
struct VtableAssignTarget {
    unsigned char unknown_0[0x10];
    int* vtable;
};
} // namespace

extern "C" void* fn_03a28cc4(void* memory, void* first, void* second, void* third) {
    VtableAssignTarget* self = static_cast<VtableAssignTarget*>(memory);
    if (self == 0) {
        self = static_cast<VtableAssignTarget*>(fn_0308e578(0x44));
    }
    if (self != 0) {
        fn_03a288a4(self, first, second, third);
        self->vtable = &data_1035b580;
    }
    return self;
}
