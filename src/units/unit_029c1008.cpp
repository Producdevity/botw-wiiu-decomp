#include "botw/teardown.h"

extern "C" bool fn_029c0e28(void* p) { return false; }

extern "C" bool fn_029c0e30(void* p) { return false; }

extern "C" bool fn_029c0e3c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017cdd8[];

extern "C" void* fn_029c0e48(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017cdd8;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029c0eb4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c0ec8(void* p) { return true; }
