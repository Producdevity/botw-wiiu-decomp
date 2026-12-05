#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489a48, data_10489a4c, data_1007be38,
                            Token, data_10485ed4, data_10486d3c, data_1007be28,
                            Token, data_10485ed0, data_10486d38, data_1007be18);

extern "C" bool fn_022f4f14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
