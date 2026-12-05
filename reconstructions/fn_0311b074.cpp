#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490144, data_104925fc, data_10282b2c,
                            Token, data_10485ed4, data_10486d3c, data_10282b1c,
                            Token, data_10485ed0, data_10486d38, data_10282b0c);

extern "C" bool fn_0311b074(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
