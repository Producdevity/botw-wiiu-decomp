#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488538, data_1048853c, data_10042d00,
                            Token, data_10485ed4, data_10486d3c, data_10042cf0,
                            Token, data_10485ed0, data_10486d38, data_10042ce0);

extern "C" bool fn_021bf868(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
