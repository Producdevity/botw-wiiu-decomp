#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490134, data_10493a0c, data_102b8344,
                            Token, data_10485ed4, data_10486d3c, data_102b8334,
                            Token, data_10485ed0, data_10486d38, data_102b8324);

extern "C" bool fn_0338f3b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
