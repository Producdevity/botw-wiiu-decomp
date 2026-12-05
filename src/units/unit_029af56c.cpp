#include "botw/teardown.h"

extern "C" bool fn_029af42c(void* p) { return false; }

extern "C" bool fn_029af434(void* p) { return false; }

extern "C" bool fn_029af440(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10178d88[];

extern "C" void* fn_029af44c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10178d88;
    return storage;
}

extern "C" void fn_029af4b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029af4c4(void* p) { return true; }

extern "C" unsigned data_104f6304;

extern "C" float data_104f6308;

extern "C" float data_104f630c;

extern "C" unsigned data_104f6310;

extern "C" const float data_10178d80;

extern "C" const float data_10178d84;

extern "C" void fn_029af56c() {
    data_104f6304 = 0;
    data_104f6308 = data_10178d80;
    data_104f630c = data_10178d84;
    data_104f6310 = 0x8004efu;
}
