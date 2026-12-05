#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487040, data_1048703c, data_10076930,
                            Pointer, data_10487038, data_10487034, data_10076920,
                            Pointer, data_10485ed4, data_10486d3c, data_100768f0,
                            Pointer, data_10485ed0, data_10486d38, data_100768e0);

extern "C" bool fn_022ccc58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
