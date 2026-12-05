#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d4d4, data_10494254, data_102d9354,
                            Token, data_10486c80, data_104912b4, data_102d9344,
                            Token, data_10486c7c, data_104912b0, data_102d92bc);

extern "C" bool fn_035323d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
