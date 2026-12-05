#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489ecc, data_10489ed0, data_10088434,
                            Token, data_10485ed4, data_10486d3c, data_100883f4,
                            Token, data_10485ed0, data_10486d38, data_100883e4);

extern "C" bool fn_0233b034(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
