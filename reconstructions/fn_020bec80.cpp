#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487354, data_10487358, data_100165c0,
                            Token, data_10485ed4, data_10486d3c, data_10016598,
                            Token, data_10485ed0, data_10486d38, data_10016588);

extern "C" bool fn_020bec80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
