#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104884bc, data_104884c0, data_100418f8,
                            Token, data_10485ed4, data_10486d3c, data_100418e8,
                            Token, data_10485ed0, data_10486d38, data_100418d8);

extern "C" bool fn_021b9718(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
