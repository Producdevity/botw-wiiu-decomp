#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104900e8, data_10494068, data_102d26a4,
                            Token, data_10485ed4, data_10486d3c, data_102d2694,
                            Token, data_10485ed0, data_10486d38, data_102d2684);

extern "C" bool fn_03506ce8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
