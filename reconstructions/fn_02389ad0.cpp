#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a338, data_1048a33c, data_10095e0c,
                            Token, data_10485ed4, data_10486d3c, data_10095dfc,
                            Token, data_10485ed0, data_10486d38, data_10095dec);

extern "C" bool fn_02389ad0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
