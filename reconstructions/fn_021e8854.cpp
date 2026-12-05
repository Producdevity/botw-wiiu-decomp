#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048884c, data_10488850, data_1004c4d4,
                            Token, data_10485ed4, data_10486d3c, data_1004c4c4,
                            Token, data_10485ed0, data_10486d38, data_1004c4b4);

extern "C" bool fn_021e8854(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
