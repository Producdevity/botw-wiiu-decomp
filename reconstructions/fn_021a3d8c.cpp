#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488370, data_10488374, data_1003dcfc,
                            Pointer, data_10487f30, data_10487f34, data_1003dcec,
                            Pointer, data_10485ed4, data_10486d3c, data_1003dcdc,
                            Pointer, data_10485ed0, data_10486d38, data_1003dccc);

extern "C" bool fn_021a3d8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
