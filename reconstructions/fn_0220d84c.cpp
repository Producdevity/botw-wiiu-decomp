#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488b78, data_10488b7c, data_10054504,
                            Token, data_10485ed4, data_10486d3c, data_100544f4,
                            Token, data_10485ed0, data_10486d38, data_100544e4);

extern "C" bool fn_0220d84c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
