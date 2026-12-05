#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488484, data_10488488, data_10040dc4,
                            Token, data_10485ed4, data_10486d3c, data_10040db4,
                            Token, data_10485ed0, data_10486d38, data_10040da4);

extern "C" bool fn_021b7070(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
