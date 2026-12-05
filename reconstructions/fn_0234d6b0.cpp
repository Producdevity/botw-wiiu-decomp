#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489ffc, data_1048a000, data_1008c254,
                            Token, data_10485ed4, data_10486d3c, data_1008c244,
                            Token, data_10485ed0, data_10486d38, data_1008c234);

extern "C" bool fn_0234d6b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
