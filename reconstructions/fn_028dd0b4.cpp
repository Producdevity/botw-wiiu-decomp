#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d350, data_1048d354, data_1015a0e4,
                            Token, data_10485ed8, data_10486e88, data_1015a0d4,
                            Token, data_10485ed0, data_10486d38, data_1015a0c4);

extern "C" bool fn_028dd0b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
