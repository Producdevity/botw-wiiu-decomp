#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487308, data_10487304, data_10015dfc,
                            Token, data_10485ed4, data_10486d3c, data_10015dec,
                            Token, data_10485ed0, data_10486d38, data_10015ddc);

extern "C" bool fn_020bc92c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
