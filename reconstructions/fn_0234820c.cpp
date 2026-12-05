#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489fc4, data_10489fc8, data_1008b60c,
                            Token, data_10485ed4, data_10486d3c, data_1008b5fc,
                            Token, data_10485ed0, data_10486d38, data_1008b5ec);

extern "C" bool fn_0234820c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
