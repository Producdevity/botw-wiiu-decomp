#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_0386689c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_039461dc(void*, void*, void*, void*);

extern "C" s32 data_10328cd4;

extern "C" s32** fn_03866908(s32** object, void* first, void* second, void* third) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(0xcU)), ((result == 0) == 0))) {
        fn_039461dc(result, first, second, third);
        *result = &data_10328cd4;
    }
    return result;
}

extern "C" unsigned data_10580e1c;

extern "C" float data_10580e20;

extern "C" float data_10580e24;

extern "C" unsigned data_10580e28;

extern "C" const float data_10328ccc;

extern "C" const float data_10328cd0;

extern "C" void fn_03867bd8() {
    data_10580e1c = 0;
    data_10580e20 = data_10328ccc;
    data_10580e24 = data_10328cd0;
    data_10580e28 = 0x8004efu;
}

extern "C" const float data_10328cc4;

extern "C" float fn_03867c18(void* p) { return data_10328cc4; }

extern "C" int fn_03867c28(void* p) { return -1; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104873fc, data_10495dd8, data_10328c90, Token,
                            data_104873f8, data_10495dd4, data_10328c80, Token, data_10486300,
                            data_10495dac, data_10328c70);

extern "C" bool fn_03867c38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
