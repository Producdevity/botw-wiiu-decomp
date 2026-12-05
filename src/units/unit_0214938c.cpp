#include "botw/teardown.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02149338(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_104a1ff8;

extern "C" float data_104a1ffc;

extern "C" float data_104a2000;

extern "C" unsigned data_104a2004;

extern "C" const float data_1002d4a4;

extern "C" const float data_1002d4a8;

extern "C" void fn_0214938c() {
    data_104a1ff8 = 0;
    data_104a1ffc = data_1002d4a4;
    data_104a2000 = data_1002d4a8;
    data_104a2004 = 0x8004efu;
}
