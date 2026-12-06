#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_0369fff8(void*);

extern "C" s32 data_103047a8;

namespace {
struct VtableAssignTarget {
    unsigned char unknown_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void* fn_0369fe9c(void* object) {
    void* result;

    result = object;
    if ((result != 0) || (result = fn_0308e578(0x14U), ((result == 0) == 0))) {
        fn_0369fff8(result);
        static_cast<VtableAssignTarget*>(result)->vtable = &data_103047a8;
    }
    return result;
}

extern "C" void fn_036a00ac(void* object, unsigned flags);

extern "C" void fn_0369fef0(void* object, unsigned flags) {
    teardown::destroy<fn_036a00ac, 0, 0>(object, flags);
}

extern "C" char* data_1047bf14;

extern "C" int fn_0369ffdc() { return *(int*)(data_1047bf14 + 788); }

extern "C" void fn_0369ffec(void*, void*) {}

extern "C" bool fn_0369fff0(void* p) { return true; }

extern "C" void fn_036a00ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

struct Opaque_036a02cc {
    unsigned flags;
};

extern "C" void fn_036a02cc(Opaque_036a02cc* object, bool enabled) {
    if (enabled)
        object->flags |= 0x4u;
    else
        object->flags = __RLWINM(object->flags, 0, 30, 28);
}

extern "C" void fn_036a0560(void* object, unsigned flags) {
    teardown::destroy<fn_036a00ac, 0, 0>(object, flags);
}

extern "C" void fn_036a05b4(void* p, const void* q) {
    *(unsigned*)((char*)p + 20) = *(const unsigned*)((const char*)q + 0);
}

extern "C" bool fn_036a0660(void* p) { return true; }

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_036a7048(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned int>(object->value | bits);
}

extern "C" void* fn_036a71c8(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 72;
    return base;
}
