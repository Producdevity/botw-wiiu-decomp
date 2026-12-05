#include "botw/teardown.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02898a54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02898b94(void* p) { return false; }

extern "C" bool fn_02898b9c(void* p) { return false; }

extern "C" bool fn_02898ba4(void* p) { return false; }

extern "C" unsigned data_104ec4b4;

extern "C" float data_104ec4b8;

extern "C" float data_104ec4bc;

extern "C" unsigned data_104ec4c0;

extern "C" const float data_101516ac;

extern "C" const float data_101516b0;

extern "C" void fn_02898bac() {
    data_104ec4b4 = 0;
    data_104ec4b8 = data_101516ac;
    data_104ec4bc = data_101516b0;
    data_104ec4c0 = 0x8004efu;
}
