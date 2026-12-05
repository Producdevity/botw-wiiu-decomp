#include "botw/teardown.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0258f5d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104d2d94;

extern "C" float data_104d2d98;

extern "C" float data_104d2d9c;

extern "C" unsigned data_104d2da0;

extern "C" const float data_100e78a8;

extern "C" const float data_100e78ac;

extern "C" void fn_0258f628() {
    data_104d2d94 = 0;
    data_104d2d98 = data_100e78a8;
    data_104d2d9c = data_100e78ac;
    data_104d2da0 = 0x8004efu;
}
