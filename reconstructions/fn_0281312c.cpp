#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d310, data_1048d314, data_1013cb9c,
                            Pointer, data_1048d2c8, data_1048d2cc, data_1013cb8c,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013cb6c,
                            Token, data_10485ed8, data_10486e88, data_1013cb5c,
                            Token, data_10485ed0, data_10486d38, data_1013cb4c);

extern "C" bool fn_0281312c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
