#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a740, data_1048a73c, data_100a2850,
                            Token, data_10485ed4, data_10486d3c, data_100a2830,
                            Token, data_10485ed0, data_10486d38, data_100a2820);

extern "C" bool fn_023ce140(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
