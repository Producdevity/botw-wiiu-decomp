#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd3c, data_10493a04, data_102b80bc,
                            Token, data_10485ed4, data_10486d3c, data_102b80ac,
                            Token, data_10485ed0, data_10486d38, data_102b809c);

extern "C" bool fn_0338e118(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
