#include "botw/teardown.h"

extern "C" bool fn_02a7547c(void* p) { return false; }

extern "C" bool fn_02a75484(void* p) { return false; }

extern "C" bool fn_02a7548c(void* p) { return true; }

extern "C" bool fn_02a7549c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10194ad4[];

extern "C" void* fn_02a754a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10194ad4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a7550c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}
