#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486d68, data_10486d6c, data_1001d40c,
                            Token, data_10485ed4, data_10486d3c, data_1001d3fc,
                            Token, data_10485ed0, data_10486d38, data_1001d3ec);

extern "C" bool fn_020eb3e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
