#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490114, data_104925f4, data_102828a0,
                            Token, data_10485ed4, data_10486d3c, data_10282890,
                            Token, data_10485ed0, data_10486d38, data_10282880);

extern "C" bool fn_0311a3c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
