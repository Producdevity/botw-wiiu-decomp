#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b01c, data_1048b018, data_100bd0a0,
                            Token, data_10485ed4, data_10486d3c, data_100bd090,
                            Token, data_10485ed0, data_10486d38, data_100bd080);

extern "C" bool fn_02468070(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
