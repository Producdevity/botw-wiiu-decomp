#include "botw/teardown.h"

extern "C" bool fn_029af92c(void* p) { return false; }

extern "C" bool fn_029af934(void* p) { return false; }

extern "C" bool fn_029af940(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10178fa8[];

extern "C" void* fn_029af94c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10178fa8;
    return storage;
}

extern "C" void fn_029af9b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029af9c4(void* p) { return true; }

struct Opaque_029505d0;

extern "C" void* fn_03519c78(const Opaque_029505d0* object);

extern "C" void fn_035106ec();

extern "C" void fn_029af9cc(int handle) {
    if (fn_03519c78((const Opaque_029505d0*)handle) != 0) {
        fn_035106ec();
    }
}
