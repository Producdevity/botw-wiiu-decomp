#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486f38, data_10486f3c, data_10046830,
                            Token, data_10485ed4, data_10486d3c, data_10046820,
                            Token, data_10485ed0, data_10486d38, data_10046810);

extern "C" bool fn_021d371c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
