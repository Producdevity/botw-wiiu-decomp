#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104892e0, data_104892e4, data_100aff68,
                            Token, data_10485ed4, data_10486d3c, data_100aff58,
                            Token, data_10485ed0, data_10486d38, data_100aff48);

extern "C" bool fn_0241f6f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
