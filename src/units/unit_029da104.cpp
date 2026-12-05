#include "botw/teardown.h"

extern "C" bool fn_029d9fd0(void* p) { return false; }

extern "C" bool fn_029d9fd8(void* p) { return false; }

extern "C" bool fn_029d9fe4(void* p) { return true; }

extern "C" void* fn_029d9ff0(void* p) { return (char*)p + 24; }

extern "C" void fn_029da0c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029da0d4(void* p) { return true; }

extern "C" unsigned data_104fa468;

extern "C" float data_104fa46c;

extern "C" float data_104fa470;

extern "C" unsigned data_104fa474;

extern "C" const float data_10182238;

extern "C" const float data_1018223c;

extern "C" void fn_029da104() {
    data_104fa468 = 0;
    data_104fa46c = data_10182238;
    data_104fa470 = data_1018223c;
    data_104fa474 = 0x8004efu;
}
