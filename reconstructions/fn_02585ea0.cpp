#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bb50, data_1048bb54, data_100e5600,
                            Token, data_10485ed8, data_10486e88, data_100e55f0,
                            Token, data_10485ed0, data_10486d38, data_100e55e0);

extern "C" bool fn_02585ea0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
