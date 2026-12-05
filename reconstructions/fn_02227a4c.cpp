#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487e58, data_10487e5c, data_1005b24c,
                            Token, data_10485ed4, data_10486d3c, data_1005b23c,
                            Token, data_10485ed0, data_10486d38, data_1005b22c);

extern "C" bool fn_02227a4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
