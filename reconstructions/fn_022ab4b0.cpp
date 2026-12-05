#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489690, data_10489694, data_100722c8,
                            Token, data_10485ed4, data_10486d3c, data_100722b8,
                            Token, data_10485ed0, data_10486d38, data_100722a8);

extern "C" bool fn_022ab4b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
