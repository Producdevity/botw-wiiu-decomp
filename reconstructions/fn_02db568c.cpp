#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10485f00, data_10491374, data_101e9c00,
                            Token, data_10485ef8, data_10491370, data_101e9be0,
                            Token, data_10485ef4, data_10491324, data_101e9a00);

extern "C" bool fn_02db568c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
