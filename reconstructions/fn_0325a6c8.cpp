#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10485f00, data_10491374, data_102990a0,
                            Token, data_10485ef8, data_10491370, data_10299020,
                            Token, data_10485ef4, data_10491324, data_10298f00);

extern "C" bool fn_0325a6c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
