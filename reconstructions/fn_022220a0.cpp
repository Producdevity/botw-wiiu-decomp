#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488de8, data_10488de4, data_10059c0c,
                            Token, data_10485ed4, data_10486d3c, data_10059bfc,
                            Token, data_10485ed0, data_10486d38, data_10059bec);

extern "C" bool fn_022220a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
