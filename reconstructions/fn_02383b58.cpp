#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a2c0, data_1048a2c4, data_100946fc,
                            Token, data_10485ed4, data_10486d3c, data_100946ec,
                            Token, data_10485ed0, data_10486d38, data_100946dc);

extern "C" bool fn_02383b58(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
