#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048719c, data_104871a0, data_10012210,
                            Token, data_10485ed4, data_10486d3c, data_10012200,
                            Token, data_10485ed0, data_10486d38, data_100121f0);

extern "C" bool fn_0209253c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
