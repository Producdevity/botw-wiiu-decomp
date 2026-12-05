#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_038661b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" const float data_10580e04;

extern "C" float fn_03866204(void* p) { return data_10580e04; }

extern "C" const float data_10580e08;

extern "C" float fn_03866210(void* p) { return data_10580e08; }

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03961f08(void*, void*, void*, void*);

extern "C" s32 data_10328b20;

extern "C" s32** fn_0386621c(s32** object, void* first, void* second, void* third) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(0xcU)), ((result == 0) == 0))) {
        fn_03961f08(result, first, second, third);
        *result = &data_10328b20;
    }
    return result;
}

extern "C" unsigned data_10580e0c;

extern "C" float data_10580e10;

extern "C" float data_10580e14;

extern "C" unsigned data_10580e18;

extern "C" const float data_10328b10;

extern "C" const float data_10328b14;

extern "C" void fn_03866740() {
    data_10580e0c = 0;
    data_10580e10 = data_10328b10;
    data_10580e14 = data_10328b14;
    data_10580e18 = 0x8004efu;
}

extern "C" const float data_10328b08;

extern "C" float fn_03866780(void* p) { return data_10328b08; }

extern "C" int fn_03866790(void* p) { return -1; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048744c, data_10496654, data_10328ae8, Pointer,
                            data_10487448, data_10496658, data_10328ad8, Pointer, data_104873f8,
                            data_10495dd4, data_10328ac8, Pointer, data_10486300, data_10495dac,
                            data_10328ab8);

extern "C" bool fn_038667a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
