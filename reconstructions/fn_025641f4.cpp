#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b80c, data_1048b810, data_100e0b5c,
                            Pointer, data_1048b804, data_1048b808, data_100e0b4c,
                            Pointer, data_10485ed8, data_10486e88, data_100e0b3c,
                            Pointer, data_10485ed0, data_10486d38, data_100e0b2c);

extern "C" bool fn_025641f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
