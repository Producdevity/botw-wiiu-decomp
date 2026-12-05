#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a6c0, data_1048a6bc, data_100a04dc,
                            Token, data_10485ed4, data_10486d3c, data_100a04cc,
                            Token, data_10485ed0, data_10486d38, data_100a04bc);

extern "C" bool fn_023be9c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
