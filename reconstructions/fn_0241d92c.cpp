#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ab98, data_1048ab94, data_100afaf0,
                            Token, data_10485ed4, data_10486d3c, data_100afae0,
                            Token, data_10485ed0, data_10486d38, data_100afad0);

extern "C" bool fn_0241d92c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
