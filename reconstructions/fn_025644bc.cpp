#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ba10, data_1048ba14, data_100e0d10,
                            Pointer, data_1048b80c, data_1048b810, data_100e0d00,
                            Pointer, data_1048b804, data_1048b808, data_100e0cf0,
                            Token, data_10485ed8, data_10486e88, data_100e0ce0,
                            Token, data_10485ed0, data_10486d38, data_100e0cd0);

extern "C" bool fn_025644bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
