#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486f4c, data_10486f50, data_1001d7dc,
                            Token, data_10485ed4, data_10486d3c, data_1001d7cc,
                            Token, data_10485ed0, data_10486d38, data_1001d7bc);

extern "C" bool fn_020ecf74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
