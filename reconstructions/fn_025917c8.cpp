#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bc20, data_1048bc24, data_100e7ac0,
                            Token, data_10485ed8, data_10486e88, data_100e7ab0,
                            Token, data_10485ed0, data_10486d38, data_100e7aa0);

extern "C" bool fn_025917c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
