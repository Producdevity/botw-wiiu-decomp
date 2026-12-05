#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10491600, data_10491604, data_10215278,
                                    Pointer, data_10485ef8, data_10491370, data_10215080,
                                    Pointer, data_10485ef4, data_10491324, data_10214f50);

extern "C" bool fn_02e4a2d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
