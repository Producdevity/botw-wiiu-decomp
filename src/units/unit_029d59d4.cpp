#include "botw/teardown.h"

extern "C" bool fn_029d56a8(void* p) { return false; }

extern "C" bool fn_029d56b0(void* p) { return false; }

extern "C" bool fn_029d56bc(void* p) { return true; }

extern "C" bool fn_029d580c(void* p) { return false; }

extern "C" bool fn_029d5814(void* p) { return false; }

extern "C" bool fn_029d5820(void* p) { return true; }

extern "C" void* fn_029d582c(void* p) { return (char*)p + 24; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10180f5c[];

extern "C" void* fn_029d5834(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10180f5c;
    return storage;
}

extern "C" void fn_029d5898(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d58ac(void* p) { return true; }
