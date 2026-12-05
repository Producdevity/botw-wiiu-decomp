#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488138, data_1048813c, data_10037fd4,
                            Token, data_10485ed4, data_10486d3c, data_10037fc4,
                            Token, data_10485ed0, data_10486d38, data_10037fb4);

extern "C" bool fn_02180f00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
