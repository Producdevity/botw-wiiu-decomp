#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104873c4, data_104873c8, data_10017b4c,
                            Token, data_10485ed4, data_10486d3c, data_10017b3c,
                            Token, data_10485ed0, data_10486d38, data_10017b2c);

extern "C" bool fn_020c7158(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
