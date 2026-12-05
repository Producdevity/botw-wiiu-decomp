#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104889b0, data_104889b4, data_1004f7c0,
                            Token, data_10485ed4, data_10486d3c, data_1004f7b0,
                            Token, data_10485ed0, data_10486d38, data_1004f7a0);

extern "C" bool fn_021f8388(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
