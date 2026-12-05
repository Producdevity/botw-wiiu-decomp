#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488558, data_1048855c, data_10043280,
                            Token, data_10485ed4, data_10486d3c, data_10043270,
                            Token, data_10485ed0, data_10486d38, data_10043260);

extern "C" bool fn_021c1f04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
