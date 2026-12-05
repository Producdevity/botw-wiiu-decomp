#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489da8, data_10489dac, data_10084e88,
                            Token, data_10485ed4, data_10486d3c, data_10084e78,
                            Token, data_10485ed0, data_10486d38, data_10084e68);

extern "C" bool fn_0231d048(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
