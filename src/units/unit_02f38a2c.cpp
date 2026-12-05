#include "botw/runtime_type_chain.h"

extern "C" int fn_02f387c0(void* p) { return 8192; }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct Object;

extern "C" void fn_037e58bc(Object*, unsigned);

extern "C" s32 data_1022a95c;

namespace {
struct Layout {
    char padding_0[0x18];
    s32* vtable;
};
} // namespace

extern "C" void fn_02f387c8(struct Object* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_1022a95c;
        fn_037e58bc(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02f38c40(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10491e68, data_10491e64, data_1022a8c8, Pointer,
                            data_10485f08, data_1048b0d8, data_1022a8b8, Pointer, data_10485eec,
                            data_104868ec, data_1022a8a8, Pointer, data_10485ee8, data_10486a8c,
                            data_1022a898);

extern "C" bool fn_02f38c48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
