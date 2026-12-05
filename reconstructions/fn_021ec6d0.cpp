#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104888ac, data_104888b0, data_1004d334,
                            Token, data_10485ed4, data_10486d3c, data_1004d324,
                            Token, data_10485ed0, data_10486d38, data_1004d314);

extern "C" bool fn_021ec6d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
