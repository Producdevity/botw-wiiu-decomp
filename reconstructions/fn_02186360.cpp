#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488188, data_1048818c, data_10039134,
                            Pointer, data_10488168, data_1048816c, data_10039124,
                            Pointer, data_10485ed4, data_10486d3c, data_100390dc,
                            Pointer, data_10485ed0, data_10486d38, data_100390cc);

extern "C" bool fn_02186360(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
