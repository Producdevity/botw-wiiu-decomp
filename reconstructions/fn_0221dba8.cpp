#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487c80, data_10487c84, data_10058f34,
                            Token, data_10485ed4, data_10486d3c, data_10058f24,
                            Token, data_10485ed0, data_10486d38, data_10058f14);

extern "C" bool fn_0221dba8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
