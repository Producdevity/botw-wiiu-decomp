#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487d00, data_10487d04, data_1002d34c,
                            Token, data_10485ed4, data_10486d3c, data_1002d33c,
                            Token, data_10485ed0, data_10486d38, data_1002d32c);

extern "C" bool fn_0214927c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
