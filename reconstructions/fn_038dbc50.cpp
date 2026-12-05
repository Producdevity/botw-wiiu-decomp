#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493cfc, data_10493d00, data_10333720,
                            Pointer, data_10485f08, data_1048b0d8, data_10333710,
                            Pointer, data_10485eec, data_104868ec, data_10333700,
                            Pointer, data_10485ee8, data_10486a8c, data_103336f0);

extern "C" bool fn_038dbc50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
