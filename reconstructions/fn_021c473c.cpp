#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488590, data_10488594, data_10043968,
                            Token, data_10485ed4, data_10486d3c, data_10043958,
                            Token, data_10485ed0, data_10486d38, data_10043948);

extern "C" bool fn_021c473c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
