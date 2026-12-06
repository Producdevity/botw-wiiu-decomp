#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02aa02b8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019f2f0[];

extern "C" void* fn_02aa02f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1019f2f0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02aa035c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_1050831c;

extern "C" float data_10508320;

extern "C" float data_10508324;

extern "C" unsigned data_10508328;

extern "C" const float data_1019f2e8;

extern "C" const float data_1019f2ec;

extern "C" void fn_02aa087c() {
    data_1050831c = 0;
    data_10508320 = data_1019f2e8;
    data_10508324 = data_1019f2ec;
    data_10508328 = 0x8004efu;
}
