#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03961f08(void*, void*, void*, void*);

extern "C" s32 data_10343a4c;

extern "C" s32** fn_03964478(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03961f08(result, param1, param2, param3);
        *result = &data_10343a4c;
    }
    return result;
}

extern "C" const float data_10343a48;

extern "C" float fn_0396453c(void* p) { return data_10343a48; }

extern "C" int fn_0396454c(void* p) { return -1; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10496c20, data_10497340, data_10343a38, Pointer,
                            data_10487448, data_10496658, data_10343a28, Pointer, data_104873f8,
                            data_10495dd4, data_10343a18, Pointer, data_10486300, data_10495dac,
                            data_10343a08);

extern "C" bool fn_0396455c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_03964658(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_10343be0;

extern "C" s32** fn_039646ac(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03961f08(result, param1, param2, param3);
        *result = &data_10343be0;
    }
    return result;
}

extern "C" s32 data_10343d20;

extern "C" s32** fn_03964774(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03961f08(result, param1, param2, param3);
        *result = &data_10343d20;
    }
    return result;
}

extern "C" const float data_10343bdc;

extern "C" float fn_0396483c(void* p) { return data_10343bdc; }

extern "C" int fn_0396484c(void* p) { return -1; }

extern "C" void fn_03964958(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" void fn_03964aa8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_10343eac;

extern "C" s32** fn_03964afc(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03961f08(result, param1, param2, param3);
        *result = &data_10343eac;
    }
    return result;
}

extern "C" const float data_10343ea8;

extern "C" float fn_03964bc4(void* p) { return data_10343ea8; }

extern "C" int fn_03964bd4(void* p) { return -1; }

extern "C" void fn_03964ce0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_10344038;

extern "C" s32** fn_03964d34(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03961f08(result, param1, param2, param3);
        *result = &data_10344038;
    }
    return result;
}

extern "C" const float data_10344034;

extern "C" float fn_03964dfc(void* p) { return data_10344034; }

extern "C" int fn_03964e0c(void* p) { return -1; }

extern "C" void fn_03964f18(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_103441c4;

extern "C" s32** fn_03964f6c(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03961f08(result, param1, param2, param3);
        *result = &data_103441c4;
    }
    return result;
}

extern "C" const float data_103441c0;

extern "C" float fn_03965034(void* p) { return data_103441c0; }

extern "C" int fn_03965044(void* p) { return -1; }

extern "C" void fn_03965150(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" void fn_039461dc(void*, void*, void*, void*);

extern "C" s32 data_1034435c;

extern "C" s32** fn_039651a4(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_039461dc(result, param1, param2, param3);
        *result = &data_1034435c;
    }
    return result;
}

extern "C" const float data_10344354;

extern "C" float fn_03965a90(void* p) { return data_10344354; }

extern "C" int fn_03965aa0(void* p) { return -1; }

extern "C" void fn_03965b6c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32** fn_039651a4(s32**, void*, void*, void*);

extern "C" s32 data_103444f0;

extern "C" s32** fn_03965bcc(s32** memory, void* first, void* second, void* third) {
    s32** object = memory;
    if (object != 0 || (object = (s32**)fn_0308e578(0xCU)) != 0) {
        fn_039651a4(object, first, second, third);
        *object = &data_103444f0;
    }
    return object;
}

extern "C" const float data_103444ec;

extern "C" float fn_03965d24(void* p) { return data_103444ec; }

extern "C" int fn_03965d34(void* p) { return -1; }

extern "C" void fn_03965e44(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" unsigned data_105957ec;

extern "C" float data_105957f0;

extern "C" float data_105957f4;

extern "C" unsigned data_105957f8;

extern "C" const float data_103446f4;

extern "C" const float data_103446f8;

extern "C" void fn_0396632c() {
    data_105957ec = 0;
    data_105957f0 = data_103446f4;
    data_105957f4 = data_103446f8;
    data_105957f8 = 0x8004efu;
}

extern "C" const float data_103446fc;

extern "C" float fn_0396636c(void* p) { return data_103446fc; }

extern "C" int fn_0396637c(void* p) { return -1; }
