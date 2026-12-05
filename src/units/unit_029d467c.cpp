#include "botw/teardown.h"

extern "C" bool fn_029d4518(void* p) { return false; }

extern "C" bool fn_029d4520(void* p) { return false; }

extern "C" bool fn_029d452c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_101808e8[];

extern "C" void* fn_029d4538(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_101808e8;
    return storage;
}

extern "C" void fn_029d459c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d45b0(void* p) { return true; }
