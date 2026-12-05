#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_03867cf4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_039461dc(void*, void*, void*, void*);

extern "C" s32 data_10328e50;

extern "C" s32** fn_03867d48(s32** object, void* first, void* second, void* third) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(0xcU)), ((result == 0) == 0))) {
        fn_039461dc(result, first, second, third);
        *result = &data_10328e50;
    }
    return result;
}

extern "C" const float data_10328e4c;

extern "C" float fn_03868f18(void* p) { return data_10328e4c; }

extern "C" int fn_03868f28(void* p) { return -1; }

extern "C" bool fn_03868f30(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487400, data_10496678, data_10328e28, Token,
                            data_104873f8, data_10495dd4, data_10328e18, Token, data_10486300,
                            data_10495dac, data_10328e08);

extern "C" bool fn_03868f38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03868ff4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" bool fn_03869048(void* p) { return false; }

extern "C" unsigned data_10580e2c;

extern "C" float data_10580e30;

extern "C" float data_10580e34;

extern "C" unsigned data_10580e38;

extern "C" const float data_10328fd8;

extern "C" const float data_10328fdc;

extern "C" void fn_038695f8() {
    data_10580e2c = 0;
    data_10580e30 = data_10328fd8;
    data_10580e34 = data_10328fdc;
    data_10580e38 = 0x8004efu;
}

extern "C" const float data_10328fe0;

extern "C" float fn_03869638(void* p) { return data_10328fe0; }

extern "C" int fn_03869648(void* p) { return -1; }
