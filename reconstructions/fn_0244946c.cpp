#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ae14, data_1048ae18, data_100b7810,
                            Token, data_10485ed4, data_10486d3c, data_100b7800,
                            Token, data_10485ed0, data_10486d38, data_100b77f0);

extern "C" bool fn_0244946c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
