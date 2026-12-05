#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1049010c, data_10491184, data_101de06c,
                            Token, data_10485ed4, data_10486d3c, data_101de05c,
                            Token, data_10485ed0, data_10486d38, data_101de04c);

extern "C" bool fn_02cfee5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
