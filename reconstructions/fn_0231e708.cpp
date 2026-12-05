#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489dd0, data_10489dd4, data_10085404,
                            Token, data_10485ed4, data_10486d3c, data_100853e4,
                            Token, data_10485ed0, data_10486d38, data_100853d4);

extern "C" bool fn_0231e708(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
