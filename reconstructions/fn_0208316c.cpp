#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048705c, data_10487060, data_1000f58c,
                            Token, data_10485ed4, data_10486d3c, data_1000f57c,
                            Token, data_10485ed0, data_10486d38, data_1000f56c);

extern "C" bool fn_0208316c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
