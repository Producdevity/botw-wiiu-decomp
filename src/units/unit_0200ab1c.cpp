#include "botw/runtime_type_chain.h"

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_02af3f8c(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_033bcc70(void*, int);

extern "C" s32 data_100027f8;

extern "C" s32 data_10002808;

extern "C" s32 data_10002820;

namespace {
struct MultiVtableOwner {
    s32* vtable;
    char unknown_4[0xE8];
    s32* vtable_EC;
    s32* vtable_F0;
};
} // namespace

extern "C" void fn_02007998(void* object, u32 flags) {
    if (object != 0) {
        static_cast<MultiVtableOwner*>(object)->vtable = &data_100027f8;
        static_cast<MultiVtableOwner*>(object)->vtable_F0 = &data_10002808;
        static_cast<MultiVtableOwner*>(object)->vtable_EC = &data_10002820;
        fn_033bcc70((char*)object + 0x7CC, 2);
        fn_02af3f8c(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_02af5bd4(void*);

extern "C" void fn_031984b4(void*, void*);

namespace {
struct VirtualObject {
    char unknown_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_02009374(void* object) {
    fn_02af5bd4(object);
    void* target = ((void* (*)(void*))((VirtualObject*)object)->vtable[195])(object);
    if (target != 0) {
        void* flag = 0;
        if (((int (*)(void*))((VirtualObject*)object)->vtable[333])(object) != 0) {
            flag = (void*)1;
        }
        fn_031984b4(target, flag);
    }
}

extern "C" void fn_033bdc20(int value, int result);

extern "C" void fn_02009e08(int value, int index) { fn_033bdc20(value + 1996, index); }

extern "C" bool fn_0200ad98(void*) { return false; }

extern "C" bool fn_0200ada4(void*) { return false; }

extern "C" bool fn_0200adac(void*) { return false; }

extern "C" bool fn_0200adbc(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486330, data_10486334, data_100021f8, Pointer,
                            data_10485ce0, data_10485ce4, data_100021a8, Pointer, data_10485cd8,
                            data_10485cdc, data_10002198, Pointer, data_10485cd0, data_10485cd4,
                            data_10002178);

extern "C" bool fn_0200af1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" const float data_1000223c;

extern "C" float fn_0200b028(void* p) { return data_1000223c; }
