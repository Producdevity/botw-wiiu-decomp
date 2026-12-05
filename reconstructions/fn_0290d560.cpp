#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dd48, data_1048dd44, data_10161a68,
                            Token, data_10485ed8, data_10486e88, data_10161a58,
                            Token, data_10485ed0, data_10486d38, data_10161a48);

extern "C" bool fn_0290d560(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
