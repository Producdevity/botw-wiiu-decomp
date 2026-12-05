#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048797c, data_10488f7c, data_100bfeb4,
                            Pointer, data_10486468, data_1048646c, data_100bfea4,
                            Pointer, data_10485ce0, data_10485ce4, data_100bfe94,
                            Token, data_10485cd8, data_10485cdc, data_100bfe84,
                            Token, data_10485cd0, data_10485cd4, data_100bfe64);

extern "C" bool fn_0247a7d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
