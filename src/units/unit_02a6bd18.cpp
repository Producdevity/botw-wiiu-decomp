#include "botw/teardown.h"

extern "C" bool fn_02a6bb2c(void* p) { return false; }

extern "C" bool fn_02a6bb34(void* p) { return false; }

extern "C" bool fn_02a6bb3c(void* p) { return true; }

extern "C" bool fn_02a6bb4c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10192a9c[];

extern "C" void* fn_02a6bb58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = data_10192a9c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a6bbc4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}
