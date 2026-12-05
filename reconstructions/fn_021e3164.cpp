#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104887bc, data_104887c0, data_1004aca4,
                            Token, data_10485ed4, data_10486d3c, data_1004ac94,
                            Token, data_10485ed0, data_10486d38, data_1004ac84);

extern "C" bool fn_021e3164(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
