#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a7e4, data_1048a7e0, data_100a4ef4,
                            Token, data_10485ed4, data_10486d3c, data_100a4ee4,
                            Token, data_10485ed0, data_10486d38, data_100a4ed4);

extern "C" bool fn_023df314(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
