#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489ff4, data_10489ff8, data_1008c110,
                            Token, data_10485ed4, data_10486d3c, data_1008c100,
                            Token, data_10485ed0, data_10486d38, data_1008c0f0);

extern "C" bool fn_0234d0d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
