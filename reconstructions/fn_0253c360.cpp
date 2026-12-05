#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b790, data_1048b794, data_100d9300,
                            Pointer, data_1048b788, data_1048b78c, data_100d92f0,
                            Pointer, data_1048b5e0, data_1048b5e4, data_100d92e0,
                            Token, data_10485ed8, data_10486e88, data_100d92d0,
                            Token, data_10485ed0, data_10486d38, data_100d92c0);

extern "C" bool fn_0253c360(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
