#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489fbc, data_10489fc0, data_1008b450,
                            Token, data_10485ed4, data_10486d3c, data_1008b440,
                            Token, data_10485ed0, data_10486d38, data_1008b430);

extern "C" bool fn_023475b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
