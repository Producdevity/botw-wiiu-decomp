#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_0217a088(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217a094(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217a0a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217a0ac(void* p) { return false; }

extern "C" bool fn_0217a0b4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104880a0, data_104880a4, data_100367e0, Pointer,
                            data_10487eb8, data_10487ebc, data_100367d0, Pointer, data_10485ed4,
                            data_10486d3c, data_100367c0, Pointer, data_10485ed0, data_10486d38,
                            data_100367b0);

extern "C" bool fn_0217a128(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02175efc(void* object, unsigned flags);

extern "C" void fn_0217a224(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02175efc, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104a5774;

extern "C" float data_104a5778;

extern "C" float data_104a577c;

extern "C" unsigned data_104a5780;

extern "C" const float data_10036970;

extern "C" const float data_10036974;

extern "C" void fn_0217a278() {
    data_104a5774 = 0;
    data_104a5778 = data_10036970;
    data_104a577c = data_10036974;
    data_104a5780 = 0x8004efu;
}
