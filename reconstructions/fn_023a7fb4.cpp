#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a52c, data_1048a530, data_1009bd9c,
                            Token, data_10485ed4, data_10486d3c, data_1009bd8c,
                            Token, data_10485ed0, data_10486d38, data_1009bd7c);

extern "C" bool fn_023a7fb4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
