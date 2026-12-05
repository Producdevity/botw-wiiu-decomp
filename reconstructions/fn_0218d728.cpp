#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104881fc, data_10488200, data_1003a3b8,
                            Token, data_10485ed4, data_10486d3c, data_1003a3a8,
                            Token, data_10485ed0, data_10486d38, data_1003a398);

extern "C" bool fn_0218d728(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
