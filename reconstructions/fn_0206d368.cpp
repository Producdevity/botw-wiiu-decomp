#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486dec, data_10486df0, data_1000b47c,
                            Token, data_10485ed4, data_10486d3c, data_1000b46c,
                            Token, data_10485ed0, data_10486d38, data_1000b45c);

extern "C" bool fn_0206d368(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
