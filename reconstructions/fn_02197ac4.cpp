#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104882bc, data_104882c0, data_1003badc,
                            Token, data_10485ed4, data_10486d3c, data_1003bacc,
                            Token, data_10485ed0, data_10486d38, data_1003babc);

extern "C" bool fn_02197ac4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
