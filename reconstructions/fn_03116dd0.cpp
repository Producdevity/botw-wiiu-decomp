#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104881d4, data_104881d0, data_102821c8,
                            Token, data_10485ed4, data_10486d3c, data_102821b8,
                            Token, data_10485ed0, data_10486d38, data_102821a8);

extern "C" bool fn_03116dd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
