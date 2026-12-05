#include "botw/teardown.h"

extern "C" bool fn_032dedb0(void* p) { return false; }

extern "C" bool fn_032dedb8(void* p) { return false; }

extern "C" bool fn_032dedc4(void* p) { return true; }

extern "C" void fn_032dee98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_032deeac(void* p) { return true; }

extern "C" unsigned data_1054d4ec;

extern "C" float data_1054d4f0;

extern "C" float data_1054d4f4;

extern "C" unsigned data_1054d4f8;

extern "C" const float data_102ab1e8;

extern "C" const float data_102ab1ec;

extern "C" void fn_032dfba0() {
    data_1054d4ec = 0;
    data_1054d4f0 = data_102ab1e8;
    data_1054d4f4 = data_102ab1ec;
    data_1054d4f8 = 0x8004efu;
}
