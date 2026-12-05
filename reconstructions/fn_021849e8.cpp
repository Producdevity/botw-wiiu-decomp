#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488160, data_10488164, data_10038c04,
                            Token, data_10485ed4, data_10486d3c, data_10038bf4,
                            Token, data_10485ed0, data_10486d38, data_10038be4);

extern "C" bool fn_021849e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
