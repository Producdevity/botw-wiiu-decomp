#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048700c, data_10487010, data_1000eb30,
                            Token, data_10485ed4, data_10486d3c, data_1000eb20,
                            Token, data_10485ed0, data_10486d38, data_1000eb10);

extern "C" bool fn_0207ff3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
