#include "botw/teardown.h"

extern "C" bool fn_029af6d8(void* p) { return false; }

extern "C" bool fn_029af6e0(void* p) { return false; }

extern "C" bool fn_029af6ec(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10178e98[];

extern "C" void* fn_029af6f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10178e98;
    return storage;
}

extern "C" void fn_029af75c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029af770(void* p) { return true; }

extern "C" unsigned data_104f6324;

extern "C" float data_104f6328;

extern "C" float data_104f632c;

extern "C" unsigned data_104f6330;

extern "C" const float data_10178e90;

extern "C" const float data_10178e94;

extern "C" void fn_029af7f0() {
    data_104f6324 = 0;
    data_104f6328 = data_10178e90;
    data_104f632c = data_10178e94;
    data_104f6330 = 0x8004efu;
}
