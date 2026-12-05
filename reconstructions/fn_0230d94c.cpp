#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489c78, data_10489c7c, data_10081a84,
                            Token, data_10485ed4, data_10486d3c, data_10081a74,
                            Token, data_10485ed0, data_10486d38, data_10081a64);

extern "C" bool fn_0230d94c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
