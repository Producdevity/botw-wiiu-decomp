#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104875d0, data_104875d4, data_1001a748,
                            Token, data_10485ed4, data_10486d3c, data_1001a738,
                            Token, data_10485ed0, data_10486d38, data_1001a728);

extern "C" bool fn_020d5e9c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
