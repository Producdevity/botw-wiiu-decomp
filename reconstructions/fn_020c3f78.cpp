#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487480, data_10487484, data_10017508,
                            Pointer, data_10487478, data_1048747c, data_100174f8,
                            Pointer, data_10485ed4, data_10486d3c, data_100174e8,
                            Pointer, data_10485ed0, data_10486d38, data_100174d8);

extern "C" bool fn_020c3f78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
