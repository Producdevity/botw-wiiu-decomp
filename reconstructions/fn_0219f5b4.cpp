#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048830c, data_10488310, data_1003cd2c,
                            Token, data_10485ed4, data_10486d3c, data_1003cd1c,
                            Token, data_10485ed0, data_10486d38, data_1003cd0c);

extern "C" bool fn_0219f5b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
