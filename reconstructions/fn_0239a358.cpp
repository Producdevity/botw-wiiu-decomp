#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a41c, data_1048a420, data_10098ac4,
                            Token, data_10485ed4, data_10486d3c, data_10098ab4,
                            Token, data_10485ed0, data_10486d38, data_10098aa4);

extern "C" bool fn_0239a358(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
