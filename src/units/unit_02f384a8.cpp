#include "botw/runtime_type_chain.h"

extern "C" int fn_02f382a4(void* p) { return 8192; }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct Object;

extern "C" void fn_037e58bc(Object*, unsigned);

extern "C" s32 data_1022a888;

namespace {
struct Layout {
    char padding_0[0x18];
    s32* vtable;
};
} // namespace

extern "C" void fn_02f382ac(struct Object* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_1022a888;
        fn_037e58bc(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02f386bc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10491fe4, data_10491fe8, data_1022a7f4, Pointer,
                            data_10485f08, data_1048b0d8, data_1022a7e4, Pointer, data_10485eec,
                            data_104868ec, data_1022a7d4, Pointer, data_10485ee8, data_10486a8c,
                            data_1022a7c4);

extern "C" bool fn_02f386c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
