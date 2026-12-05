#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b9a0, data_1048b9a4, data_100dfa38,
                            Token, data_10485ed8, data_10486e88, data_100dfa28,
                            Token, data_10485ed0, data_10486d38, data_100dfa18);

extern "C" bool fn_02560808(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
