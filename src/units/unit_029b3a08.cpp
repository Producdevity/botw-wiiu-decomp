#include "botw/teardown.h"

extern "C" bool fn_029b395c(void* p) { return false; }

extern "C" bool fn_029b3964(void* p) { return false; }

extern "C" bool fn_029b3970(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179e98[];

extern "C" void* fn_029b397c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10179e98;
    return storage;
}

extern "C" void fn_029b39e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b39f4(void* p) { return true; }

extern "C" unsigned data_104f6738;

extern "C" float data_104f673c;

extern "C" float data_104f6740;

extern "C" unsigned data_104f6744;

extern "C" const float data_10179e90;

extern "C" const float data_10179e94;

extern "C" void fn_029b3a08() {
    data_104f6738 = 0;
    data_104f673c = data_10179e90;
    data_104f6740 = data_10179e94;
    data_104f6744 = 0x8004efu;
}
