#include "botw/teardown.h"

extern "C" bool fn_029c8ffc(void* p) { return false; }

extern "C" bool fn_029c9004(void* p) { return false; }

extern "C" bool fn_029c9010(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c9130(void*, const void*);

extern "C" unsigned char data_1017e2c0[];

extern "C" void* fn_029c9040(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_029c9130(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017e2c0;
    return storage;
}

extern "C" bool fn_029c90a8(void* p) { return false; }

extern "C" bool fn_029c90b0(void* p) { return false; }

extern "C" bool fn_029c90b8(void* p) { return true; }

extern "C" bool fn_029c90c4(void* p) { return true; }

extern "C" float fn_029c90d0(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_029c90dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_104f85e4;

extern "C" float data_104f85e8;

extern "C" float data_104f85ec;

extern "C" unsigned data_104f85f0;

extern "C" const float data_1017e348;

extern "C" const float data_1017e34c;

extern "C" void fn_029c90f0() {
    data_104f85e4 = 0;
    data_104f85e8 = data_1017e348;
    data_104f85ec = data_1017e34c;
    data_104f85f0 = 0x8004efu;
}
