#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd00, data_104925d4, data_102813f0,
                            Token, data_10485ed4, data_10486d3c, data_102813e0,
                            Token, data_10485ed0, data_10486d38, data_102813d0);

extern "C" bool fn_031133c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
