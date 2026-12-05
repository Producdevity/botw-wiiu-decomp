#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d370, data_1048d374, data_1013e814,
                            Pointer, data_1048d0f8, data_1048d0fc, data_1013e7c4,
                            Pointer, data_104892c8, data_1048b1fc, data_1013e76c,
                            Token, data_10485ed8, data_10486e88, data_1013e75c,
                            Token, data_10485ed0, data_10486d38, data_1013e74c);

extern "C" bool fn_02820a4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
