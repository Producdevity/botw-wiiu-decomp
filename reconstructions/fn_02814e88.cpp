#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d320, data_1048d324, data_1013cf70,
                            Token, data_10485ed8, data_10486e88, data_1013cf60,
                            Token, data_10485ed0, data_10486d38, data_1013cf50);

extern "C" bool fn_02814e88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
