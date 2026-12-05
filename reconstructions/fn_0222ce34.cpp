#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488eb0, data_10488eac, data_1005c338,
                            Token, data_10485ed4, data_10486d3c, data_1005c328,
                            Token, data_10485ed0, data_10486d38, data_1005c318);

extern "C" bool fn_0222ce34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
