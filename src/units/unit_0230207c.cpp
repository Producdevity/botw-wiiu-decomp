#include "botw/teardown.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02302028(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_104b6298;

extern "C" float data_104b629c;

extern "C" float data_104b62a0;

extern "C" unsigned data_104b62a4;

extern "C" const float data_1007e99c;

extern "C" const float data_1007e9a0;

extern "C" void fn_0230207c() {
    data_104b6298 = 0;
    data_104b629c = data_1007e99c;
    data_104b62a0 = data_1007e9a0;
    data_104b62a4 = 0x8004efu;
}
