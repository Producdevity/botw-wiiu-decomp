#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488824, data_10488828, data_1004bb64,
                            Token, data_10485ed4, data_10486d3c, data_1004bb54,
                            Token, data_10485ed0, data_10486d38, data_1004bb44);

extern "C" bool fn_021e61e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
