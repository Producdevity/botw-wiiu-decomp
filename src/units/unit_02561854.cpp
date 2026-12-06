#include "botw/runtime_type_chain.h"

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_0255f854(void*, void*);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03458948(void*);

extern "C" unsigned char data_100e0110[];

extern "C" unsigned char data_100e0250[];

namespace {
struct ResourceVtableOwner {
    char unknown_0[0xC];
    u8* vtable;
    char unknown_10[0x24];
    u8* secondaryVtable;
    char unknown_38[0x28];
    void* resource;
};
} // namespace

extern "C" void fn_02561460(void* object, s32 flags) {
    if (object != 0) {
        void* resource = static_cast<ResourceVtableOwner*>(object)->resource;
        static_cast<ResourceVtableOwner*>(object)->vtable = data_100e0110;
        static_cast<ResourceVtableOwner*>(object)->secondaryVtable = data_100e0250;
        if (resource != 0) {
            fn_03458948(resource);
            static_cast<ResourceVtableOwner*>(object)->resource = 0;
        }
        fn_0255f854(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0255fa8c(void*, const void*);

extern "C" void* fn_025614fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0255fa8c(storage, a);
    *(const void**)((char*)storage + 12) = data_100e0110;
    *(const void**)((char*)storage + 52) = data_100e0250;
    *(unsigned*)((char*)storage + 96) = 0;
    return storage;
}

extern "C" unsigned data_104d0d2c;

extern "C" float data_104d0d30;

extern "C" float data_104d0d34;

extern "C" unsigned data_104d0d38;

extern "C" const float data_100e0108;

extern "C" const float data_100e010c;

extern "C" void fn_02561854() {
    data_104d0d2c = 0;
    data_104d0d30 = data_100e0108;
    data_104d0d34 = data_100e010c;
    data_104d0d38 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b9d8, data_1048b9dc, data_100e0090, Pointer,
                            data_1048b9a0, data_1048b9a4, data_100e0080, Pointer, data_10485ed8,
                            data_10486e88, data_100e0070, Pointer, data_10485ed0, data_10486d38,
                            data_100e0060);

extern "C" bool fn_02561894(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
