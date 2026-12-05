#include "botw/teardown.h"

extern "C" bool fn_029adbc0(void* p) { return false; }

extern "C" bool fn_029adbc8(void* p) { return false; }

extern "C" bool fn_029adbd0(void* p) { return true; }

extern "C" bool fn_029adbe0(void* p) { return true; }

extern "C" void fn_029adbec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_104f6280;

extern "C" float data_104f6284;

extern "C" float data_104f6288;

extern "C" unsigned data_104f628c;

extern "C" const float data_101789ec;

extern "C" const float data_101789f0;

extern "C" void fn_029ade98() {
    data_104f6280 = 0;
    data_104f6284 = data_101789ec;
    data_104f6288 = data_101789f0;
    data_104f628c = 0x8004efu;
}
