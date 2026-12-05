#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e0a8, data_1048e0ac, data_1016b564,
                            Token, data_10485ed8, data_10486e88, data_1016b554,
                            Token, data_10485ed0, data_10486d38, data_1016b544);

extern "C" bool fn_0293dd5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
