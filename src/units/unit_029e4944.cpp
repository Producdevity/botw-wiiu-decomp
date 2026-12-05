#include "botw/teardown.h"

extern "C" bool fn_029e474c(void* p) { return false; }

extern "C" bool fn_029e4754(void* p) { return false; }

extern "C" bool fn_029e4760(void* p) { return true; }

extern "C" bool fn_029e476c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029cc86c(void*, const void*);

extern "C" unsigned char data_101844d0[];

extern "C" void* fn_029e4774(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_029cc86c(storage, arg);
    *(const void**)((char*)storage + 16) = data_101844d0;
    return storage;
}

extern "C" void fn_029cc964(void* object, unsigned flags);

extern "C" void fn_029e47d8(void* object, unsigned flags) {
    teardown::destroy<fn_029cc964, 0, 0>(object, flags);
}
