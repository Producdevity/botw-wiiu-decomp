#include "botw/teardown.h"

extern "C" float fn_03184af4(void* p) { return *(float*)((char*)p + 60); }

extern "C" void fn_03180fb8(void* object, unsigned flags);

extern "C" void fn_03184afc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03180fb8, 0, 0>(object, release_flags);
}

extern "C" unsigned data_1054b878;

extern "C" float data_1054b87c;

extern "C" float data_1054b880;

extern "C" unsigned data_1054b884;

extern "C" const float data_1028b978;

extern "C" const float data_1028b97c;

extern "C" void fn_03184ec8() {
    data_1054b878 = 0;
    data_1054b87c = data_1028b978;
    data_1054b880 = data_1028b97c;
    data_1054b884 = 0x8004efu;
}

extern "C" bool fn_03184f08(void* p) { return true; }

extern "C" bool fn_03184f18(void* p) { return false; }

extern "C" bool fn_03184f20(void* p) { return true; }

extern "C" bool fn_03184f2c(void* p) { return false; }
