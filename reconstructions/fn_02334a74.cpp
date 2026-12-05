#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489eac, data_10489eb0, data_10087748,
                            Token, data_10485ed4, data_10486d3c, data_10087738,
                            Token, data_10485ed0, data_10486d38, data_10087728);

extern "C" bool fn_02334a74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
