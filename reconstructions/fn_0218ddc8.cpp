#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488204, data_10488208, data_1003a5ec,
                            Token, data_10485ed4, data_10486d3c, data_1003a5dc,
                            Token, data_10485ed0, data_10486d38, data_1003a5cc);

extern "C" bool fn_0218ddc8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
