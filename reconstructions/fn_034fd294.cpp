#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10493c20, data_10493fcc, data_102d0d18,
                            Pointer, data_10493c1c, data_10493fc8, data_102d0d08,
                            Pointer, data_10485f08, data_1048b0d8, data_102d0cf8,
                            Token, data_10485eec, data_104868ec, data_102d0ce8,
                            Token, data_10485ee8, data_10486a8c, data_102d0cd8);

extern "C" bool fn_034fd294(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
