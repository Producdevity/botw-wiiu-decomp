#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048887c, data_10488880, data_1004ca9c,
                            Token, data_10485ed4, data_10486d3c, data_1004ca8c,
                            Token, data_10485ed0, data_10486d38, data_1004ca7c);

extern "C" bool fn_021ea3f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
