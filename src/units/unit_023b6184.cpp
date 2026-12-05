#include "botw/teardown.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b6130(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_104c093c;

extern "C" float data_104c0940;

extern "C" float data_104c0944;

extern "C" unsigned data_104c0948;

extern "C" const float data_1009ea24;

extern "C" const float data_1009ea28;

extern "C" void fn_023b6184() {
    data_104c093c = 0;
    data_104c0940 = data_1009ea24;
    data_104c0944 = data_1009ea28;
    data_104c0948 = 0x8004efu;
}
