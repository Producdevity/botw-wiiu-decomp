#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489fd4, data_10489fd8, data_1008b998,
                            Token, data_10485ed4, data_10486d3c, data_1008b988,
                            Token, data_10485ed0, data_10486d38, data_1008b978);

extern "C" bool fn_02349c30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
