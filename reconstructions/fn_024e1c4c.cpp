#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b36c, data_1048b368, data_100cba48,
                            Token, data_10485ed8, data_10486e88, data_100cba10,
                            Token, data_10485ed0, data_10486d38, data_100cba00);

extern "C" bool fn_024e1c4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
