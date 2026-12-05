#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048882c, data_10488830, data_1004bcc8,
                            Token, data_10485ed4, data_10486d3c, data_1004bcb8,
                            Token, data_10485ed0, data_10486d38, data_1004bca8);

extern "C" bool fn_021e6650(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
