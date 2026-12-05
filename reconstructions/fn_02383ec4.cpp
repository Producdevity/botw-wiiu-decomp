#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a2c8, data_1048a2cc, data_10094840,
                            Token, data_10485ed4, data_10486d3c, data_10094830,
                            Token, data_10485ed0, data_10486d38, data_10094820);

extern "C" bool fn_02383ec4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
