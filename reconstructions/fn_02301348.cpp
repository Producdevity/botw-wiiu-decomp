#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489b58, data_10489b5c, data_1007e498,
                            Token, data_10485ed4, data_10486d3c, data_1007e488,
                            Token, data_10485ed0, data_10486d38, data_1007e478);

extern "C" bool fn_02301348(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
