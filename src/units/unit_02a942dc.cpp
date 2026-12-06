#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02a941d0(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019c2fc[];

extern "C" void* fn_02a94210(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1019c2fc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a94274(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned char data_10463ed1;

extern "C" unsigned char fn_02a942c8() { return data_10463ed1; }
