#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104875b0, data_104875b4, data_1001a288,
                            Token, data_10485ed4, data_10486d3c, data_1001a278,
                            Token, data_10485ed0, data_10486d38, data_1001a268);

extern "C" bool fn_020d4d2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
