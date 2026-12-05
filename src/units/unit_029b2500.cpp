#include "botw/teardown.h"

extern "C" bool fn_029b22ac(void* p) { return false; }

extern "C" bool fn_029b22b4(void* p) { return false; }

extern "C" bool fn_029b22bc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179834[];

extern "C" void* fn_029b22cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10179834;
    return storage;
}

extern "C" void fn_029b2330(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b2344(void* p) { return true; }
