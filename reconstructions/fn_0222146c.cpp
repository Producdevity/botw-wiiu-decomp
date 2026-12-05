#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488ddc, data_10488de0, data_10059a98,
                            Token, data_10485ed4, data_10486d3c, data_10059a88,
                            Token, data_10485ed0, data_10486d38, data_10059a78);

extern "C" bool fn_0222146c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
