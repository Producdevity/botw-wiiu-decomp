#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b02c, data_1048b028, data_100bd6d0,
                            Token, data_10485ed4, data_10486d3c, data_100bd6c0,
                            Token, data_10485ed0, data_10486d38, data_100bd6b0);

extern "C" bool fn_0246a48c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
