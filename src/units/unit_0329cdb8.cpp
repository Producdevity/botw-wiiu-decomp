#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_102a2ae0[];

extern "C" void* fn_0329cba4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_102a2ae0;
    return storage;
}

extern "C" void fn_0329cc08(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0329cc1c(void* p) { return true; }

extern "C" unsigned data_1054ce08;

extern "C" float data_1054ce0c;

extern "C" float data_1054ce10;

extern "C" unsigned data_1054ce14;

extern "C" const float data_102a2ad8;

extern "C" const float data_102a2adc;

extern "C" void fn_0329cdb8() {
    data_1054ce08 = 0;
    data_1054ce0c = data_102a2ad8;
    data_1054ce10 = data_102a2adc;
    data_1054ce14 = 0x8004efu;
}
