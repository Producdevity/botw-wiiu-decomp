#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048aef4, data_1048aef8, data_100b9f84,
                            Token, data_10485ed4, data_10486d3c, data_100b9f74,
                            Token, data_10485ed0, data_10486d38, data_100b9f64);

extern "C" bool fn_02456f50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
