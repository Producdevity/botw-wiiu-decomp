#include "botw/teardown.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020e0bdc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_1049e86c;

extern "C" float data_1049e870;

extern "C" float data_1049e874;

extern "C" unsigned data_1049e878;

extern "C" const float data_1001c6e8;

extern "C" const float data_1001c6ec;

extern "C" void fn_020e0c30() {
    data_1049e86c = 0;
    data_1049e870 = data_1001c6e8;
    data_1049e874 = data_1001c6ec;
    data_1049e878 = 0x8004efu;
}
