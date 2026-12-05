#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ca40, data_1048ca44, data_1011f634,
                            Token, data_10485ed8, data_10486e88, data_1011f624,
                            Token, data_10485ed0, data_10486d38, data_1011f614);

extern "C" bool fn_0272f61c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
