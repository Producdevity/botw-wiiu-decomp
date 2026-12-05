#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488570, data_10488574, data_10043564,
                            Token, data_10485ed4, data_10486d3c, data_10043554,
                            Token, data_10485ed0, data_10486d38, data_10043544);

extern "C" bool fn_021c2b88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
