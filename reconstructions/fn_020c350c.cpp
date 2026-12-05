#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104873dc, data_104873e0, data_100171d4,
                            Token, data_10485ed4, data_10486d3c, data_100171c4,
                            Token, data_10485ed0, data_10486d38, data_100171b4);

extern "C" bool fn_020c350c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
