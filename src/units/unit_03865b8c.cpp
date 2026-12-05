#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03863a00(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03863ebc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03865bf0(void* p) { return true; }

extern "C" int fn_03865bf8(void* p) { return -1; }

extern "C" float fn_03865c04(void* p) { return *(float*)((char*)p + 8); }

extern "C" short fn_03865c0c(void* p) { return *(short*)((char*)p + 6); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104873ec, data_10495dcc, data_10328778, Pointer,
                            data_104873e8, data_10495dc8, data_10328768, Pointer, data_104873e4,
                            data_10495dc4, data_10328758, Pointer, data_10486300, data_10495dac,
                            data_10328748);

extern "C" bool fn_03865c14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
