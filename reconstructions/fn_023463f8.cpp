#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489fac, data_10489fb0, data_1008b1d4,
                            Token, data_10485ed4, data_10486d3c, data_1008b1c4,
                            Token, data_10485ed0, data_10486d38, data_1008b1b4);

extern "C" bool fn_023463f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
