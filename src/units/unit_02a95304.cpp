#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a951d4(void* p) { return false; }

extern "C" bool fn_02a951dc(void* p) { return false; }

extern "C" bool fn_02a951e4(void* p) { return true; }

extern "C" bool fn_02a951ec(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02a951f8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019c7c4[];

extern "C" void* fn_02a95238(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1019c7c4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a9529c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned char data_10463ec6;

extern "C" unsigned char fn_02a952f0() { return data_10463ec6; }
