#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486f0c, data_10486f10, data_1000d6a4,
                            Token, data_10485ed4, data_10486d3c, data_1000d694,
                            Token, data_10485ed0, data_10486d38, data_1000d684);

extern "C" bool fn_02079038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
