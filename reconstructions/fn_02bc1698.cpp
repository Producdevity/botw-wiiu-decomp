#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fc54, data_104905b8, data_101b7d70,
                            Token, data_10485ed4, data_10486d3c, data_101b7d60,
                            Token, data_10485ed0, data_10486d38, data_101b7d50);

extern "C" bool fn_02bc1698(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
