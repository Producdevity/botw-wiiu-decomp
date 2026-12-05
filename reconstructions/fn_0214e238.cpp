#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487d68, data_10487d6c, data_1002e1f8,
                            Token, data_10485ed4, data_10486d3c, data_1002e1e8,
                            Token, data_10485ed0, data_10486d38, data_1002e1d8);

extern "C" bool fn_0214e238(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
