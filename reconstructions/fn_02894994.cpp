#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d970, data_1048d974, data_101503e8,
                            Token, data_10485ed8, data_10486e88, data_101503d8,
                            Token, data_10485ed0, data_10486d38, data_101503c8);

extern "C" bool fn_02894994(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
