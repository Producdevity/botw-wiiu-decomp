#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ca4c, data_1048ca48, data_1011f888,
                            Token, data_10485ed8, data_10486e88, data_1011f878,
                            Token, data_10485ed0, data_10486d38, data_1011f868);

extern "C" bool fn_0272fd2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
