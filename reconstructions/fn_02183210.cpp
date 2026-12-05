#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488150, data_10488154, data_1003885c,
                            Token, data_10485ed4, data_10486d3c, data_1003884c,
                            Token, data_10485ed0, data_10486d38, data_1003883c);

extern "C" bool fn_02183210(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
