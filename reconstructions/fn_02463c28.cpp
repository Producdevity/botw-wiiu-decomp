#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048aff0, data_1048aff4, data_100bc7b0,
                            Token, data_10485ed4, data_10486d3c, data_100bc7a0,
                            Token, data_10485ed0, data_10486d38, data_100bc790);

extern "C" bool fn_02463c28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
