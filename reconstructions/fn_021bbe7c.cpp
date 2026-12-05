#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104884f0, data_104884f4, data_10042188,
                            Token, data_10485ed4, data_10486d3c, data_10042178,
                            Token, data_10485ed0, data_10486d38, data_10042168);

extern "C" bool fn_021bbe7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
