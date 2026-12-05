#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a014, data_1048a018, data_1008c65c,
                            Token, data_10485ed4, data_10486d3c, data_1008c64c,
                            Token, data_10485ed0, data_10486d38, data_1008c63c);

extern "C" bool fn_0234f70c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
