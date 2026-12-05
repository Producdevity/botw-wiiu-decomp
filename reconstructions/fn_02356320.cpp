#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a064, data_1048a068, data_1008d4e0,
                            Token, data_10485ed4, data_10486d3c, data_1008d4d0,
                            Token, data_10485ed0, data_10486d38, data_1008d4c0);

extern "C" bool fn_02356320(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
