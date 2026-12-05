#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488d48, data_10488d4c, data_10058508,
                            Token, data_10485ed4, data_10486d3c, data_100584f8,
                            Token, data_10485ed0, data_10486d38, data_100584e8);

extern "C" bool fn_0221bc50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
