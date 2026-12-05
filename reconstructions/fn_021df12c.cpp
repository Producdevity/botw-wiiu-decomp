#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048876c, data_10488770, data_10049e90,
                            Token, data_10485ed4, data_10486d3c, data_10049e80,
                            Token, data_10485ed0, data_10486d38, data_10049e70);

extern "C" bool fn_021df12c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
