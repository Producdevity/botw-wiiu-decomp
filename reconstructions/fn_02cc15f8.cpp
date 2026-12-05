#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ffdc, data_1049107c, data_101d61a0,
                            Token, data_10485ed4, data_10486d3c, data_101d6190,
                            Token, data_10485ed0, data_10486d38, data_101d6180);

extern "C" bool fn_02cc15f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
