#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048afa0, data_1048afa4, data_100bbd5c,
                            Token, data_10485ed4, data_10486d3c, data_100bbd4c,
                            Token, data_10485ed0, data_10486d38, data_100bbd3c);

extern "C" bool fn_02460f7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
