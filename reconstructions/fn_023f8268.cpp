#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a948, data_1048a94c, data_100a8e7c,
                            Token, data_10485ed4, data_10486d3c, data_100a8e6c,
                            Token, data_10485ed0, data_10486d38, data_100a8e5c);

extern "C" bool fn_023f8268(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
