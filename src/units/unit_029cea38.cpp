#include "botw/teardown.h"

extern "C" bool fn_029ce7c4(void* p) { return false; }

extern "C" bool fn_029ce7cc(void* p) { return false; }

extern "C" bool fn_029ce7d4(void* p) { return true; }

extern "C" bool fn_029ce7e0(void* p) { return true; }

extern "C" void fn_029ce7ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c43c0(void*, const void*);

extern "C" unsigned char data_1017f49c[];

extern "C" void* fn_029ce804(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(176);
        if (!storage)
            return storage;
    }
    fn_029c43c0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017f49c;
    return storage;
}

extern "C" void fn_029c8610(void* object, unsigned flags);

extern "C" void fn_029ce868(void* object, unsigned flags) {
    teardown::destroy<fn_029c8610, 0, 0>(object, flags);
}
