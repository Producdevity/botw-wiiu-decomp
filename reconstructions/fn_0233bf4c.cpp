#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489ee4, data_10489ee8, data_10088710,
                            Pointer, data_10489edc, data_10489ee0, data_10088700,
                            Pointer, data_10489ecc, data_10489ed0, data_100886f0,
                            Token, data_10485ed4, data_10486d3c, data_100886e0,
                            Token, data_10485ed0, data_10486d38, data_100886d0);

extern "C" bool fn_0233bf4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
