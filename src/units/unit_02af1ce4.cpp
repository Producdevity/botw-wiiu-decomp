#include "botw/teardown.h"

extern "C" void fn_02af0830(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02af0844(void* p) { return (char*)p + 16; }

extern "C" bool fn_02af0850(void* p) { return false; }

extern "C" void fn_02af0df4(void*);

namespace {
struct VTable {
    char padding_0[0x134];
    void (*method_134)(void*);
};

struct Other {
    char padding_0[0xE8];
    VTable* vtable;
};
} // namespace

extern "C" void fn_02af0ea0(void* object, void* other) {
    Other* target = (Other*)other;
    target->vtable->method_134(target);
    fn_02af0df4(object);
}
