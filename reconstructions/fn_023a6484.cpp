#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a4ec, data_1048a4f0, data_1009b478,
                            Token, data_10485ed4, data_10486d3c, data_1009b468,
                            Token, data_10485ed0, data_10486d38, data_1009b458);

extern "C" bool fn_023a6484(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
