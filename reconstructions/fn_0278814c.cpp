#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cba8, data_1048cbac, data_1012c7d4,
                            Token, data_10485ed8, data_10486e88, data_1012c7c4,
                            Token, data_10485ed0, data_10486d38, data_1012c7b4);

extern "C" bool fn_0278814c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
