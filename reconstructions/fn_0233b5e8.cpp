#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489ed4, data_10489ed8, data_100885a4,
                            Pointer, data_10489ecc, data_10489ed0, data_10088594,
                            Pointer, data_10485ed4, data_10486d3c, data_10088584,
                            Pointer, data_10485ed0, data_10486d38, data_10088574);

extern "C" bool fn_0233b5e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
