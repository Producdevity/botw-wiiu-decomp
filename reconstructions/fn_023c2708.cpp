#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a6e4, data_1048a6e8, data_100a0ec8,
                            Token, data_10485ed4, data_10486d3c, data_100a0eb8,
                            Token, data_10485ed0, data_10486d38, data_100a0ea8);

extern "C" bool fn_023c2708(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
