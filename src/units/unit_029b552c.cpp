#include "botw/teardown.h"

extern "C" bool fn_029b53e4(void* p) { return false; }

extern "C" bool fn_029b53ec(void* p) { return false; }

extern "C" bool fn_029b53f8(void* p) { return true; }

extern "C" bool fn_029b5404(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029b527c(void*, const void*);

extern "C" unsigned char data_1017a638[];

extern "C" void* fn_029b540c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_029b527c(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017a638;
    return storage;
}

extern "C" void fn_029b52e0(void* object, unsigned flags);

extern "C" void fn_029b5470(void* object, unsigned flags) {
    teardown::destroy<fn_029b52e0, 0, 0>(object, flags);
}

extern "C" unsigned data_104f6a20;

extern "C" float data_104f6a24;

extern "C" float data_104f6a28;

extern "C" unsigned data_104f6a2c;

extern "C" const float data_1017a630;

extern "C" const float data_1017a634;

extern "C" void fn_029b552c() {
    data_104f6a20 = 0;
    data_104f6a24 = data_1017a630;
    data_104f6a28 = data_1017a634;
    data_104f6a2c = 0x8004efu;
}
