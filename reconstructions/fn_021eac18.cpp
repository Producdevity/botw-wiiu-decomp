#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488894, data_10488898, data_1004cdf0,
                            Pointer, data_1048888c, data_10488890, data_1004cde0,
                            Pointer, data_10485ed4, data_10486d3c, data_1004cdd0,
                            Pointer, data_10485ed0, data_10486d38, data_1004cdc0);

extern "C" bool fn_021eac18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
