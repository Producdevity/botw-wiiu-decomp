#include "botw/teardown.h"

extern "C" void fn_020f4538(void* object, unsigned flags);

extern "C" void fn_0210dd78(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020f4538, 0, 0>(object, release_flags);
}

extern "C" unsigned data_1049f734;

extern "C" float data_1049f738;

extern "C" float data_1049f73c;

extern "C" unsigned data_1049f740;

extern "C" const float data_100237e4;

extern "C" const float data_100237e8;

extern "C" void fn_0210ddcc() {
    data_1049f734 = 0;
    data_1049f738 = data_100237e4;
    data_1049f73c = data_100237e8;
    data_1049f740 = 0x8004efu;
}
