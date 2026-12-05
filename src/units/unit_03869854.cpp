#include "botw/teardown.h"

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_03869758(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" unsigned data_10580e3c;

extern "C" float data_10580e40;

extern "C" float data_10580e44;

extern "C" unsigned data_10580e48;

extern "C" const float data_10329130;

extern "C" const float data_10329134;

extern "C" void fn_03869854() {
    data_10580e3c = 0;
    data_10580e40 = data_10329130;
    data_10580e44 = data_10329134;
    data_10580e48 = 0x8004efu;
}
