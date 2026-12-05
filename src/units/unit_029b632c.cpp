#include "botw/teardown.h"

extern "C" bool fn_029b61ac(void* p) { return false; }

extern "C" bool fn_029b61b4(void* p) { return false; }

extern "C" bool fn_029b61c0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017aa2c[];

extern "C" void* fn_029b61cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017aa2c;
    return storage;
}

extern "C" void fn_029b6230(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b6244(void* p) { return true; }

extern "C" unsigned data_104f6bc4;

extern "C" float data_104f6bc8;

extern "C" float data_104f6bcc;

extern "C" unsigned data_104f6bd0;

extern "C" const float data_1017aa24;

extern "C" const float data_1017aa28;

extern "C" void fn_029b632c() {
    data_104f6bc4 = 0;
    data_104f6bc8 = data_1017aa24;
    data_104f6bcc = data_1017aa28;
    data_104f6bd0 = 0x8004efu;
}
