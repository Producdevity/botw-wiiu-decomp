#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104897cc, data_104897d0, data_10073868,
                            Token, data_10485ed4, data_10486d3c, data_10073858,
                            Token, data_10485ed0, data_10486d38, data_10073848);

extern "C" bool fn_022ba830(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
