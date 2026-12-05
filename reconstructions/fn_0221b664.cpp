#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488d40, data_10488d44, data_10058338,
                            Token, data_10485ed4, data_10486d3c, data_10058318,
                            Token, data_10485ed0, data_10486d38, data_10058308);

extern "C" bool fn_0221b664(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
