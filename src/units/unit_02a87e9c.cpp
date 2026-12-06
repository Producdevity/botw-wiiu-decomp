#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a87d64(void* p) { return false; }

extern "C" bool fn_02a87d6c(void* p) { return false; }

extern "C" bool fn_02a87d74(void* p) { return true; }

extern "C" bool fn_02a87d7c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02a87d88(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10199538[];

extern "C" void* fn_02a87dc8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10199538;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a87e2c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_02a87e80(void* object) {
    return (((*(unsigned*)(*(char**)object + 868)) >> 26) & 1) ^ 1;
}
