#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ba34, data_1048ba30, data_100e1040,
                            Pointer, data_1048ba2c, data_1048ba28, data_100e1030,
                            Pointer, data_10485ed8, data_10486e88, data_100e1020,
                            Pointer, data_10485ed0, data_10486d38, data_100e1010);

extern "C" bool fn_025652d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
