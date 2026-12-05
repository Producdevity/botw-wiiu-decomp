#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104881cc, data_104881c8, data_10039d24,
                            Pointer, data_104881b4, data_104881b0, data_10039d14,
                            Pointer, data_10485ed4, data_10486d3c, data_10039d04,
                            Pointer, data_10485ed0, data_10486d38, data_10039cf4);

extern "C" bool fn_0218a548(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
