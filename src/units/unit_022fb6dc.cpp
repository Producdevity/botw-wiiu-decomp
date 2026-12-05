#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1007d2a8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022fa35c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022fb470(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022fa35c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1007d2a8;
    void* member = (char*)storage + 44;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_022fa430(void* object, unsigned flags);

extern "C" void fn_022fb504(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022fa430, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104b615c;

extern "C" float data_104b6160;

extern "C" float data_104b6164;

extern "C" unsigned data_104b6168;

extern "C" const float data_1007d2a0;

extern "C" const float data_1007d2a4;

extern "C" void fn_022fb6dc() {
    data_104b615c = 0;
    data_104b6160 = data_1007d2a0;
    data_104b6164 = data_1007d2a4;
    data_104b6168 = 0x8004efu;
}

extern "C" bool fn_022fb71c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022fb728(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022fb734(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022fb740(void* p) { return false; }

extern "C" bool fn_022fb748(void* p) { return false; }

extern "C" bool fn_022fb750(void* p) { return true; }

extern "C" bool fn_022fb758(void* p) { return false; }

extern "C" bool fn_022fb760(void* p) { return false; }

extern "C" bool fn_022fb768(void* p) { return true; }

extern "C" bool fn_022fb774(void* p) { return false; }

extern "C" bool fn_022fb77c(void* p) { return false; }

extern "C" bool fn_022fb784(void* p) { return true; }

extern "C" bool fn_022fb78c(void* p) { return false; }

extern "C" bool fn_022fb7ac(void* p) { return false; }

extern "C" bool fn_022fb964(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489af4, data_10489af8, data_1007d280, Pointer,
                            data_10487558, data_1048755c, data_1007d270, Pointer, data_10485ed4,
                            data_10486d3c, data_1007d260, Pointer, data_10485ed0, data_10486d38,
                            data_1007d250);

extern "C" bool fn_022fb96c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
