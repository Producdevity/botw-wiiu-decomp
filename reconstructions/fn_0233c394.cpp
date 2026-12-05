#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489edc, data_10489ee0, data_10088888,
                            Pointer, data_10489ecc, data_10489ed0, data_10088878,
                            Pointer, data_10485ed4, data_10486d3c, data_10088868,
                            Pointer, data_10485ed0, data_10486d38, data_10088858);

extern "C" bool fn_0233c394(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
