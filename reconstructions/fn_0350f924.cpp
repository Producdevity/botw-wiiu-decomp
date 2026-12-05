#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490248, data_104940e4, data_102d4208,
                            Token, data_10485ed8, data_10486e88, data_102d41f8,
                            Token, data_10485ed0, data_10486d38, data_102d41e8);

extern "C" bool fn_0350f924(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
