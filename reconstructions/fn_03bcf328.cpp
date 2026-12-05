#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_104974b4, data_104974b8, data_103ce758,
                                    Pointer, data_10485ef8, data_10491370, data_103ce580,
                                    Pointer, data_10485ef4, data_10491324, data_103ce290);

extern "C" bool fn_03bcf328(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
