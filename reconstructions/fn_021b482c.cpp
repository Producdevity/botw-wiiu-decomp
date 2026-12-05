#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048844c, data_10488450, data_100406dc,
                            Token, data_10485ed4, data_10486d3c, data_100406cc,
                            Token, data_10485ed0, data_10486d38, data_100406bc);

extern "C" bool fn_021b482c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
