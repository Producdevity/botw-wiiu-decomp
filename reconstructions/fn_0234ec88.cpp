#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a00c, data_1048a010, data_1008c50c,
                            Token, data_10485ed4, data_10486d3c, data_1008c4fc,
                            Token, data_10485ed0, data_10486d38, data_1008c4ec);

extern "C" bool fn_0234ec88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
