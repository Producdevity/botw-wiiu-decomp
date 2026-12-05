#include "botw/teardown.h"

extern "C" bool fn_029b2900(void* p) { return false; }

extern "C" bool fn_029b2908(void* p) { return false; }

extern "C" bool fn_029b2910(void* p) { return true; }

extern "C" bool fn_029b2924(void* p) { return true; }

extern "C" void fn_029b2930(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_029c6038(void* object, unsigned flags);

extern "C" void fn_029b2a70(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x38);
        fn_029c6038(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104f66c8;

extern "C" float data_104f66cc;

extern "C" float data_104f66d0;

extern "C" unsigned data_104f66d4;

extern "C" const float data_10179a34;

extern "C" const float data_10179a38;

extern "C" void fn_029b2ae0() {
    data_104f66c8 = 0;
    data_104f66cc = data_10179a34;
    data_104f66d0 = data_10179a38;
    data_104f66d4 = 0x8004efu;
}
