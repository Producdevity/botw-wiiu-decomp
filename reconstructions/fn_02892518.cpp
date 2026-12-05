#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d948, data_1048d94c, data_1014fd94,
                            Token, data_10485ed8, data_10486e88, data_1014fd84,
                            Token, data_10485ed0, data_10486d38, data_1014fd74);

extern "C" bool fn_02892518(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
