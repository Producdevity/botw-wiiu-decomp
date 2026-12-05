#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a350, data_1048a354, data_10096280,
                            Token, data_10485ed4, data_10486d3c, data_10096270,
                            Token, data_10485ed0, data_10486d38, data_10096260);

extern "C" bool fn_0238ad90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
