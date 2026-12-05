#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fe30, data_10492928, data_1029b108,
                            Token, data_10485ed4, data_10486d3c, data_1029b0f8,
                            Token, data_10485ed0, data_10486d38, data_1029b0e8);

extern "C" bool fn_0326ab30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
