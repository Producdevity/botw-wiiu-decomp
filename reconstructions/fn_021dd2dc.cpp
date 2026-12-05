#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488724, data_10488728, data_100495fc,
                            Token, data_10485ed4, data_10486d3c, data_100495ec,
                            Token, data_10485ed0, data_10486d38, data_100495dc);

extern "C" bool fn_021dd2dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
