#include "botw/teardown.h"

extern "C" bool fn_029c4198(void* p) { return false; }

extern "C" bool fn_029c41a0(void* p) { return false; }

extern "C" bool fn_029c41ac(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c84d4(void*, const void*);

extern "C" unsigned char data_1017d494[];

extern "C" void* fn_029c41b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(172);
        if (!storage)
            return storage;
    }
    fn_029c84d4(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017d494;
    return storage;
}

extern "C" void fn_029c8610(void* object, unsigned flags);

extern "C" void fn_029c421c(void* object, unsigned flags) {
    teardown::destroy<fn_029c8610, 0, 0>(object, flags);
}

extern "C" unsigned data_104f7e7c;

extern "C" float data_104f7e80;

extern "C" float data_104f7e84;

extern "C" unsigned data_104f7e88;

extern "C" const float data_1017d48c;

extern "C" const float data_1017d490;

extern "C" void fn_029c42f4() {
    data_104f7e7c = 0;
    data_104f7e80 = data_1017d48c;
    data_104f7e84 = data_1017d490;
    data_104f7e88 = 0x8004efu;
}
