#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048903c, data_1048c1c0, data_100fff60,
                            Token, data_10485ed8, data_10486e88, data_100ffee8,
                            Token, data_10485ed0, data_10486d38, data_100ffed8);

extern "C" bool fn_02650ad4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
