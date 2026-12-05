#include "botw/teardown.h"

extern "C" bool fn_032dfbe0(void* p) { return false; }

extern "C" bool fn_032dfbe8(void* p) { return false; }

extern "C" bool fn_032dfbf4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_102ab298[];

extern "C" void* fn_032dfc00(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_102ab298;
    return storage;
}

extern "C" void fn_032dfc64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_032dfc78(void* p) { return true; }

extern "C" unsigned data_1054d4fc;

extern "C" float data_1054d500;

extern "C" float data_1054d504;

extern "C" unsigned data_1054d508;

extern "C" const float data_102ab290;

extern "C" const float data_102ab294;

extern "C" void fn_032dfdf0() {
    data_1054d4fc = 0;
    data_1054d500 = data_102ab290;
    data_1054d504 = data_102ab294;
    data_1054d508 = 0x8004efu;
}
