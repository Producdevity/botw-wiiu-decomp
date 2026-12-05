#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104a5328;

extern "C" float data_104a532c;

extern "C" float data_104a5330;

extern "C" unsigned data_104a5334;

extern "C" const float data_10035af4;

extern "C" const float data_10035af8;

extern "C" void fn_02173d38() {
    data_104a5328 = 0;
    data_104a532c = data_10035af4;
    data_104a5330 = data_10035af8;
    data_104a5334 = 0x8004efu;
}

extern "C" bool fn_02173d78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02173d84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02173d90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02173d9c(void* p) { return false; }

extern "C" bool fn_02173da4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488070, data_10488074, data_10035ad4, Pointer,
                            data_10487eb8, data_10487ebc, data_10035ac4, Pointer, data_10485ed4,
                            data_10486d3c, data_10035ab4, Pointer, data_10485ed0, data_10486d38,
                            data_10035aa4);

extern "C" bool fn_02173e18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
