#include "botw/teardown.h"

extern "C" bool fn_029ded94(void* p) { return false; }

extern "C" bool fn_029ded9c(void* p) { return false; }

extern "C" bool fn_029deda8(void* p) { return true; }

extern "C" void fn_029deea0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029deeb4(void* p) { return true; }

extern "C" unsigned data_104faa0c;

extern "C" float data_104faa10;

extern "C" float data_104faa14;

extern "C" unsigned data_104faa18;

extern "C" const float data_101834d0;

extern "C" const float data_101834d4;

extern "C" void fn_029df0d0() {
    data_104faa0c = 0;
    data_104faa10 = data_101834d0;
    data_104faa14 = data_101834d4;
    data_104faa18 = 0x8004efu;
}
