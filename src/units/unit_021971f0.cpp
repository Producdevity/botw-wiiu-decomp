#include "botw/teardown.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02197194(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021971e8(const unsigned char*) { return false; }

extern "C" unsigned data_104a6fdc;

extern "C" float data_104a6fe0;

extern "C" float data_104a6fe4;

extern "C" unsigned data_104a6fe8;

extern "C" const float data_1003bab4;

extern "C" const float data_1003bab8;

extern "C" void fn_021971f0() {
    data_104a6fdc = 0;
    data_104a6fe0 = data_1003bab4;
    data_104a6fe4 = data_1003bab8;
    data_104a6fe8 = 0x8004efu;
}
