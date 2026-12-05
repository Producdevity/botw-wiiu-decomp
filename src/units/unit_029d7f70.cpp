#include "botw/teardown.h"

extern "C" bool fn_029d7eac(void* p) { return false; }

extern "C" bool fn_029d7eb4(void* p) { return false; }

extern "C" bool fn_029d7ec0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10181a0c[];

extern "C" void* fn_029d7ecc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10181a0c;
    return storage;
}

extern "C" void fn_029d7f30(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d7f44(void* p) { return true; }

extern "C" unsigned data_104fa014;

extern "C" float data_104fa018;

extern "C" float data_104fa01c;

extern "C" unsigned data_104fa020;

extern "C" const float data_10181a04;

extern "C" const float data_10181a08;

extern "C" void fn_029d7f70() {
    data_104fa014 = 0;
    data_104fa018 = data_10181a04;
    data_104fa01c = data_10181a08;
    data_104fa020 = 0x8004efu;
}
