#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a144, data_1048a148, data_1008fe60,
                            Pointer, data_10487128, data_10487124, data_1008fe38,
                            Pointer, data_10485ed4, data_10486d3c, data_1008fe10,
                            Pointer, data_10485ed0, data_10486d38, data_1008fe00);

extern "C" bool fn_02363f60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
