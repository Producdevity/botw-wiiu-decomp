#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104877a0, data_1048779c, data_1001f3c0,
                            Token, data_10485ed4, data_10486d3c, data_1001f3b0,
                            Token, data_10485ed0, data_10486d38, data_1001f3a0);

extern "C" bool fn_020f6c38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
