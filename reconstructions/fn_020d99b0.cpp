#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104875e0, data_104875dc, data_1001a8e0,
                            Token, data_10485ed4, data_10486d3c, data_1001a898,
                            Token, data_10485ed0, data_10486d38, data_1001a888);

extern "C" bool fn_020d99b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
