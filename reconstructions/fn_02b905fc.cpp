#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fbdc, data_10490534, data_101b27b8,
                            Token, data_10485ed4, data_10486d3c, data_101b27a8,
                            Token, data_10485ed0, data_10486d38, data_101b2798);

extern "C" bool fn_02b905fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
