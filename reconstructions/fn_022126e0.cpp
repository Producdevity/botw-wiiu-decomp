#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488c08, data_10488c0c, data_10055900,
                            Token, data_10485ed4, data_10486d3c, data_100558f0,
                            Token, data_10485ed0, data_10486d38, data_100558e0);

extern "C" bool fn_022126e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
