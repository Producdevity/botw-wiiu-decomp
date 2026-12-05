#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a310, data_1048a314, data_10095784,
                            Token, data_10485ed4, data_10486d3c, data_10095774,
                            Token, data_10485ed0, data_10486d38, data_10095764);

extern "C" bool fn_02387f08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
