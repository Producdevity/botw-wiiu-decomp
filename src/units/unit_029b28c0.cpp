#include "botw/teardown.h"

extern "C" bool fn_029b2718(void* p) { return false; }

extern "C" bool fn_029b2720(void* p) { return false; }

extern "C" bool fn_029b2728(void* p) { return true; }

extern "C" bool fn_029b273c(void* p) { return true; }

extern "C" void fn_029b2748(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179984[];

extern "C" void* fn_029b275c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10179984;
    return storage;
}

extern "C" unsigned data_104f66b8;

extern "C" float data_104f66bc;

extern "C" float data_104f66c0;

extern "C" unsigned data_104f66c4;

extern "C" const float data_1017997c;

extern "C" const float data_10179980;

extern "C" void fn_029b28c0() {
    data_104f66b8 = 0;
    data_104f66bc = data_1017997c;
    data_104f66c0 = data_10179980;
    data_104f66c4 = 0x8004efu;
}
