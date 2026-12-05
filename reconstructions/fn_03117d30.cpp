#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490108, data_104925f0, data_10282350,
                            Token, data_10485ed4, data_10486d3c, data_10282340,
                            Token, data_10485ed0, data_10486d38, data_10282330);

extern "C" bool fn_03117d30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
