#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ffe8, data_10491088, data_101d6708,
                            Token, data_10485ed4, data_10486d3c, data_101d66f8,
                            Token, data_10485ed0, data_10486d38, data_101d66e8);

extern "C" bool fn_02cc86d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
