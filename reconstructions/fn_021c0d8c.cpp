#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488548, data_1048854c, data_10042fc0,
                            Token, data_10485ed4, data_10486d3c, data_10042fb0,
                            Token, data_10485ed0, data_10486d38, data_10042fa0);

extern "C" bool fn_021c0d8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
