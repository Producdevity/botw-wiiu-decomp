#include "botw/teardown.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e9f7c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104e6338;

extern "C" float data_104e633c;

extern "C" float data_104e6340;

extern "C" unsigned data_104e6344;

extern "C" const float data_101374ec;

extern "C" const float data_101374f0;

extern "C" void fn_027e9fd0() {
    data_104e6338 = 0;
    data_104e633c = data_101374ec;
    data_104e6340 = data_101374f0;
    data_104e6344 = 0x8004efu;
}
