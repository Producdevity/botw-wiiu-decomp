#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bb80, data_1048bb84, data_100e5dbc,
                            Pointer, data_1048bb78, data_1048bb7c, data_100e5dac,
                            Pointer, data_10485ed8, data_10486e88, data_100e5d9c,
                            Pointer, data_10485ed0, data_10486d38, data_100e5d8c);

extern "C" bool fn_02588738(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
