#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a554, data_1048a558, data_1009c3b4,
                            Token, data_10485ed4, data_10486d3c, data_1009c3a4,
                            Token, data_10485ed0, data_10486d38, data_1009c394);

extern "C" bool fn_023a94f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
