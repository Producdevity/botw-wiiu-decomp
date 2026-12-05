#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ddbc, data_1048ddc0, data_10163a58,
                            Token, data_10485ed8, data_10486e88, data_10163a48,
                            Token, data_10485ed0, data_10486d38, data_10163a38);

extern "C" bool fn_02915d18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
