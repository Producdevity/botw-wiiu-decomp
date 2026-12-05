#include "botw/teardown.h"

extern "C" bool fn_029cd8dc(void* p) { return false; }

extern "C" bool fn_029cd8e4(void* p) { return false; }

extern "C" bool fn_029cd8f0(void* p) { return true; }

extern "C" void* fn_029cd8fc(void* p) { return (char*)p + 16; }

extern "C" void fn_029cd9f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029cda0c(void* p) { return true; }

extern "C" unsigned data_104f8c54;

extern "C" float data_104f8c58;

extern "C" float data_104f8c5c;

extern "C" unsigned data_104f8c60;

extern "C" const float data_1017f1e8;

extern "C" const float data_1017f1ec;

extern "C" void fn_029cdf10() {
    data_104f8c54 = 0;
    data_104f8c58 = data_1017f1e8;
    data_104f8c5c = data_1017f1ec;
    data_104f8c60 = 0x8004efu;
}
