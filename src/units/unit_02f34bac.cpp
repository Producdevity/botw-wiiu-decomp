#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02f342fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02f3444c(void* p) { return false; }

extern "C" void* fn_02f347a0(void* p) { return (char*)p + 76; }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct Object;

extern "C" void fn_037e58bc(Object*, unsigned);

extern "C" s32 data_1022a280;

namespace {
struct Layout {
    char unknown_0[0x18];
    s32* vtable;
};
} // namespace

extern "C" void fn_02f34948(struct Object* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_1022a280;
        fn_037e58bc(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02f34dc0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10491978, data_1049197c, data_1022a1ec, Pointer,
                            data_10485f08, data_1048b0d8, data_1022a1dc, Pointer, data_10485eec,
                            data_104868ec, data_1022a1cc, Pointer, data_10485ee8, data_10486a8c,
                            data_1022a1bc);

extern "C" bool fn_02f34dc8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
