#include "botw/teardown.h"

extern "C" bool fn_02a63da0(void* p) { return false; }

extern "C" bool fn_02a63da8(void* p) { return false; }

extern "C" bool fn_02a63db0(void* p) { return true; }

extern "C" bool fn_02a63dc0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10190b14[];

extern "C" void* fn_02a63dcc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10190b14;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a63e30(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_10504f68;

extern "C" float data_10504f6c;

extern "C" float data_10504f70;

extern "C" unsigned data_10504f74;

extern "C" const float data_10190b0c;

extern "C" const float data_10190b10;

extern "C" void fn_02a63fb4() {
    data_10504f68 = 0;
    data_10504f6c = data_10190b0c;
    data_10504f70 = data_10190b10;
    data_10504f74 = 0x8004efu;
}
