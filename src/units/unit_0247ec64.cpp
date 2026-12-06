#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02af3f8c(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03126a1c(void*, s32);

extern "C" s32 data_100c0a58;

extern "C" s32 data_100c0a68;

extern "C" s32 data_100c0a80;

namespace {
struct TripleVtableOwner {
    s32* vtable;
    char unknown_4[0xE8];
    s32* vtable_EC;
    s32* vtable_F0;
};
} // namespace

extern "C" void fn_0247ed68(void* object, s32 flags) {
    if (object != 0) {
        static_cast<TripleVtableOwner*>(object)->vtable = &data_100c0a58;
        static_cast<TripleVtableOwner*>(object)->vtable_F0 = &data_100c0a68;
        static_cast<TripleVtableOwner*>(object)->vtable_EC = &data_100c0a80;
        fn_03126a1c((char*)object + 0x7D0, 2);
        fn_02af3f8c(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_0247edec(void* p) { return true; }

extern "C" bool fn_0247ee28(void* p) { return false; }

extern "C" const float data_100c096c;

extern "C" float fn_0247ee34(void* p) { return data_100c096c; }

extern "C" bool fn_0247ee40(void* p) { return false; }

extern "C" bool fn_0247ee48(void* p) { return false; }

extern "C" bool fn_0247ee58(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488eb8, data_10488eb4, data_100c0954, Pointer,
                            data_10485ce0, data_10485ce4, data_100c0944, Pointer, data_10485cd8,
                            data_10485cdc, data_100c0934, Pointer, data_10485cd0, data_10485cd4,
                            data_100c0924);

extern "C" bool fn_0247eff8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
