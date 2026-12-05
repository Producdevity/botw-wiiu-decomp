#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489f2c, data_10489f30, data_100894e4,
                            Pointer, data_10487130, data_10487158, data_100894d4,
                            Pointer, data_10485ed4, data_10486d3c, data_100894c4,
                            Pointer, data_10485ed0, data_10486d38, data_100894b4);

extern "C" bool fn_023405d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
