#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048728c, data_10487290, data_10015204,
                            Token, data_10485ed4, data_10486d3c, data_100151f4,
                            Token, data_10485ed0, data_10486d38, data_100151e4);

extern "C" bool fn_020b4ee8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
