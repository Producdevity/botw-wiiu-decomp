#include "botw/teardown.h"

extern "C" unsigned char fn_035de28c(void* p) { return *((unsigned char*)p + 736); }

extern "C" unsigned data_105581f0;

extern "C" float data_105581f4;

extern "C" float data_105581f8;

extern "C" unsigned data_105581fc;

extern "C" const float data_102eee30;

extern "C" const float data_102eee34;

extern "C" void fn_035de330() {
    data_105581f0 = 0;
    data_105581f4 = data_102eee30;
    data_105581f8 = data_102eee34;
    data_105581fc = 0x8004efu;
}

extern "C" void fn_035de370(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
