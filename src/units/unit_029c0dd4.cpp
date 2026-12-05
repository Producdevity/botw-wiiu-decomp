#include "botw/teardown.h"

extern "C" bool fn_029c0be8(void* p) { return false; }

extern "C" bool fn_029c0bf0(void* p) { return false; }

extern "C" bool fn_029c0bf8(void* p) { return true; }

extern "C" bool fn_029c0c04(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c0350(void*, const void*);

extern "C" unsigned char data_1017ccf4[];

extern "C" void* fn_029c0c10(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_029c0350(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017ccf4;
    return storage;
}

extern "C" void fn_029c03e4(void* object, unsigned flags);

extern "C" void fn_029c0c74(void* object, unsigned flags) {
    teardown::destroy<fn_029c03e4, 0, 0>(object, flags);
}
