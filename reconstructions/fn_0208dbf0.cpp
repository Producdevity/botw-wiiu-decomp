#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487128, data_10487124, data_10011138,
                            Token, data_10485ed4, data_10486d3c, data_10011128,
                            Token, data_10485ed0, data_10486d38, data_10011118);

extern "C" bool fn_0208dbf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
