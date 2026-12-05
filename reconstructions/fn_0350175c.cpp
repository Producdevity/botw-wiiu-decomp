#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd58, data_1049400c, data_102d1948,
                            Token, data_10485ed4, data_10486d3c, data_102d1938,
                            Token, data_10485ed0, data_10486d38, data_102d1928);

extern "C" bool fn_0350175c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
