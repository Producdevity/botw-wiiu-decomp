#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104871c0, data_104871c4, data_100126dc,
                            Token, data_10485ed4, data_10486d3c, data_100126cc,
                            Token, data_10485ed0, data_10486d38, data_100126bc);

extern "C" bool fn_0209399c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
