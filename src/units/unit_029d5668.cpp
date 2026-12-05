#include "botw/teardown.h"

extern "C" bool fn_029d5568(void* p) { return false; }

extern "C" bool fn_029d5570(void* p) { return false; }

extern "C" bool fn_029d557c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029d47e0(void*, const void*);

extern "C" unsigned char data_10180dd0[];

extern "C" void* fn_029d5588(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_029d47e0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10180dd0;
    return storage;
}

extern "C" void fn_029d4850(void* object, unsigned flags);

extern "C" void fn_029d55ec(void* object, unsigned flags) {
    teardown::destroy<fn_029d4850, 0, 0>(object, flags);
}

extern "C" unsigned data_104f9c80;

extern "C" float data_104f9c84;

extern "C" float data_104f9c88;

extern "C" unsigned data_104f9c8c;

extern "C" const float data_10180dc8;

extern "C" const float data_10180dcc;

extern "C" void fn_029d5668() {
    data_104f9c80 = 0;
    data_104f9c84 = data_10180dc8;
    data_104f9c88 = data_10180dcc;
    data_104f9c8c = 0x8004efu;
}
