#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489de8, data_10489dec, data_100858a0,
                            Token, data_10485ed4, data_10486d3c, data_10085890,
                            Token, data_10485ed0, data_10486d38, data_10085880);

extern "C" bool fn_023203c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
