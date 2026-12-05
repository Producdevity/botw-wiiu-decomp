#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fef4, data_10494064, data_102d251c,
                            Token, data_10485ed4, data_10486d3c, data_102d250c,
                            Token, data_10485ed0, data_10486d38, data_102d24fc);

extern "C" bool fn_0350551c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
