#include "botw/teardown.h"

extern "C" bool fn_029b59bc(void* p) { return false; }

extern "C" bool fn_029b59c4(void* p) { return false; }

extern "C" bool fn_029b59d0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017a81c[];

extern "C" void* fn_029b59dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017a81c;
    return storage;
}

extern "C" void fn_029b5a40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b5a54(void* p) { return true; }

extern "C" unsigned data_104f6a50;

extern "C" float data_104f6a54;

extern "C" float data_104f6a58;

extern "C" unsigned data_104f6a5c;

extern "C" const float data_1017a814;

extern "C" const float data_1017a818;

extern "C" void fn_029b5b1c() {
    data_104f6a50 = 0;
    data_104f6a54 = data_1017a814;
    data_104f6a58 = data_1017a818;
    data_104f6a5c = 0x8004efu;
}
