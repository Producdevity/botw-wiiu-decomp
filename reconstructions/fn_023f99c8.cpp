#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a968, data_1048a96c, data_100a93ac,
                            Token, data_10485ed4, data_10486d3c, data_100a939c,
                            Token, data_10485ed0, data_10486d38, data_100a938c);

extern "C" bool fn_023f99c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
