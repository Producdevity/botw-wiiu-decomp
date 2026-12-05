#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d520, data_1048d524, data_10142b18,
                            Pointer, data_1048d0f8, data_1048d0fc, data_10142ac8,
                            Pointer, data_104892c8, data_1048b1fc, data_10142a90,
                            Token, data_10485ed8, data_10486e88, data_10142a80,
                            Token, data_10485ed0, data_10486d38, data_10142a70);

extern "C" bool fn_0283c5c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
