#include "botw/teardown.h"

extern "C" bool fn_029c9840(void* p) { return false; }

extern "C" bool fn_029c9848(void* p) { return false; }

extern "C" bool fn_029c9854(void* p) { return true; }

extern "C" bool fn_029c9860(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017e600[];

extern "C" void* fn_029c9868(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017e600;
    return storage;
}

extern "C" void fn_029c98cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c98e0(void* p) { return true; }
