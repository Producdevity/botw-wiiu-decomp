#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a330, data_1048a334, data_10095cc4,
                            Token, data_10485ed4, data_10486d3c, data_10095cb4,
                            Token, data_10485ed0, data_10486d38, data_10095ca4);

extern "C" bool fn_02388fac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
