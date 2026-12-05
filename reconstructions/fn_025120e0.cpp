#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486e8c, data_10486e90, data_100d43f8,
                            Token, data_10485ed8, data_10486e88, data_100d43e8,
                            Token, data_10485ed0, data_10486d38, data_100d43d8);

extern "C" bool fn_025120e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
