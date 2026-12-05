#include "botw/teardown.h"

extern "C" bool fn_029ca57c(void* p) { return false; }

extern "C" bool fn_029ca584(void* p) { return false; }

extern "C" bool fn_029ca590(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017e9b0[];

extern "C" void* fn_029ca59c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017e9b0;
    return storage;
}

extern "C" void fn_029ca600(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029ca614(void* p) { return true; }
