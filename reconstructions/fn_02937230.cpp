#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e064, data_1048e060, data_1016aa20,
                            Token, data_10485ed8, data_10486e88, data_1016aa10,
                            Token, data_10485ed0, data_10486d38, data_1016aa00);

extern "C" bool fn_02937230(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
