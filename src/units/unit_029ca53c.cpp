#include "botw/teardown.h"

extern "C" bool fn_029ca340(void* p) { return false; }

extern "C" bool fn_029ca348(void* p) { return false; }

extern "C" bool fn_029ca354(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017e8dc[];

extern "C" void* fn_029ca360(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017e8dc;
    *(unsigned char*)((char*)storage + 20) = 1;
    return storage;
}

extern "C" void fn_029ca3cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029ca3e0(void* p) { return true; }

extern "C" unsigned data_104f87c0;

extern "C" float data_104f87c4;

extern "C" float data_104f87c8;

extern "C" unsigned data_104f87cc;

extern "C" const float data_1017e8d4;

extern "C" const float data_1017e8d8;

extern "C" void fn_029ca53c() {
    data_104f87c0 = 0;
    data_104f87c4 = data_1017e8d4;
    data_104f87c8 = data_1017e8d8;
    data_104f87cc = 0x8004efu;
}
