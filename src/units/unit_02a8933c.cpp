#include "botw/teardown.h"

extern "C" bool fn_02a89220(void* p) { return false; }

extern "C" bool fn_02a89228(void* p) { return false; }

extern "C" bool fn_02a89230(void* p) { return true; }

extern "C" bool fn_02a89240(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10199948[];

extern "C" void* fn_02a8924c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10199948;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a892b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_10506dd0;

extern "C" float data_10506dd4;

extern "C" float data_10506dd8;

extern "C" unsigned data_10506ddc;

extern "C" const float data_10199940;

extern "C" const float data_10199944;

extern "C" void fn_02a8933c() {
    data_10506dd0 = 0;
    data_10506dd4 = data_10199940;
    data_10506dd8 = data_10199944;
    data_10506ddc = 0x8004efu;
}
