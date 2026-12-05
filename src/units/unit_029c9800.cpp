#include "botw/teardown.h"

extern "C" bool fn_029c9630(void* p) { return false; }

extern "C" bool fn_029c9638(void* p) { return false; }

extern "C" bool fn_029c9644(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c7390(void*, const void*);

extern "C" unsigned char data_1017e568[];

extern "C" void* fn_029c9650(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029c7390(storage, a);
    *(const void**)((char*)storage + 16) = data_1017e568;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_029c7400(void* object, unsigned flags);

extern "C" void fn_029c96bc(void* object, unsigned flags) {
    teardown::destroy<fn_029c7400, 0, 0>(object, flags);
}

extern "C" unsigned data_104f8628;

extern "C" float data_104f862c;

extern "C" float data_104f8630;

extern "C" unsigned data_104f8634;

extern "C" const float data_1017e560;

extern "C" const float data_1017e564;

extern "C" void fn_029c9800() {
    data_104f8628 = 0;
    data_104f862c = data_1017e560;
    data_104f8630 = data_1017e564;
    data_104f8634 = 0x8004efu;
}
