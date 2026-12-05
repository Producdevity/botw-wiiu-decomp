#include "botw/teardown.h"

extern "C" bool fn_02a890c4(void* p) { return false; }

extern "C" bool fn_02a890cc(void* p) { return false; }

extern "C" bool fn_02a890d4(void* p) { return true; }

extern "C" bool fn_02a890e4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101998c8[];

extern "C" void* fn_02a890f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_101998c8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a89154(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_10506dc0;

extern "C" float data_10506dc4;

extern "C" float data_10506dc8;

extern "C" unsigned data_10506dcc;

extern "C" const float data_101998c0;

extern "C" const float data_101998c4;

extern "C" void fn_02a891e0() {
    data_10506dc0 = 0;
    data_10506dc4 = data_101998c0;
    data_10506dc8 = data_101998c4;
    data_10506dcc = 0x8004efu;
}
