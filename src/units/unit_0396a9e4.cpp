#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_0396a88c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03969dcc(void*, void*, void*, void*);

extern "C" s32 data_10346024;

extern "C" s32** fn_0396a8e0(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969dcc(result, param1, param2, param3);
        *result = &data_10346024;
    }
    return result;
}

extern "C" unsigned data_1059581c;

extern "C" float data_10595820;

extern "C" float data_10595824;

extern "C" unsigned data_10595828;

extern "C" const float data_10346018;

extern "C" const float data_1034601c;

extern "C" void fn_0396a9e4() {
    data_1059581c = 0;
    data_10595820 = data_10346018;
    data_10595824 = data_1034601c;
    data_10595828 = 0x8004efu;
}

extern "C" const float data_10346020;

extern "C" float fn_0396aa24(void* p) { return data_10346020; }

extern "C" int fn_0396aa34(void* p) { return -1; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487444, data_10497398, data_10346004, Pointer,
                            data_10487410, data_10497360, data_10345ff4, Pointer, data_10487404,
                            data_1049667c, data_10345fe4, Token, data_104873f8, data_10495dd4,
                            data_10345fd4, Token, data_10486300, data_10495dac, data_10345fc4);

extern "C" bool fn_0396aa48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
