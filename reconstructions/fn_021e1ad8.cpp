#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048879c, data_104887a0, data_1004a664,
                            Token, data_10485ed4, data_10486d3c, data_1004a654,
                            Token, data_10485ed0, data_10486d38, data_1004a644);

extern "C" bool fn_021e1ad8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
