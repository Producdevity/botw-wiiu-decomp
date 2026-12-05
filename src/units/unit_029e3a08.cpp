#include "botw/teardown.h"

extern "C" bool fn_029e381c(void* p) { return false; }

extern "C" bool fn_029e3824(void* p) { return false; }

extern "C" bool fn_029e3830(void* p) { return true; }

extern "C" bool fn_029e383c(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10184248[];

extern "C" void* fn_029e3844(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10184248;
    return storage;
}

extern "C" void fn_029e38a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029e38bc(void* p) { return true; }
