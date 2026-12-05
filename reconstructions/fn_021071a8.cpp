#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487874, data_10487878, data_100220bc,
                            Token, data_10485ed4, data_10486d3c, data_100220ac,
                            Token, data_10485ed0, data_10486d38, data_1002209c);

extern "C" bool fn_021071a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
