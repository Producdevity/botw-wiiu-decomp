#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489260, data_1048925c, data_10067940,
                            Token, data_10485ed4, data_10486d3c, data_10067930,
                            Token, data_10485ed0, data_10486d38, data_10067920);

extern "C" bool fn_0226c61c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
