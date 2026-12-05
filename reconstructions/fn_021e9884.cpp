#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488864, data_10488868, data_1004c8cc,
                            Token, data_10485ed4, data_10486d3c, data_1004c8bc,
                            Token, data_10485ed0, data_10486d38, data_1004c8ac);

extern "C" bool fn_021e9884(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
