#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a3bc, data_1048a3c0, data_10097654,
                            Token, data_10485ed4, data_10486d3c, data_10097644,
                            Token, data_10485ed0, data_10486d38, data_10097634);

extern "C" bool fn_02393d80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
